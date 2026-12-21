#!/usr/bin/env python3
from __future__ import annotations

import argparse
import ctypes
import datetime
import html
import http.server
import json
import math
import os
import pathlib
import re
import shutil
import socketserver
import subprocess
import sys
import time
import urllib.parse
from dataclasses import asdict, dataclass
from typing import Callable

import dc
import server
import soap
import wowclient
from pools import DEFAULT_DIFF, rows_for_run
from pulls import Corpus
from raidobs import geometry, overhead, subtitles
from raidobs.trace import Trace
from raidtest import CORE, DC_RUNS_FILE, SETTLE_S
from wowclient import ClientError

LOCKS = server.LOCK_DIR.parent
RECORDING = "recording"
OUT_ROOT = pathlib.Path("D:/OBSRecordings/raid-pov")
LIVE_DIR = "_live"
FFMPEG = pathlib.Path("A:/Whisper/ffmpeg/bin/ffmpeg.exe")
WOW_CLIENT = pathlib.Path("A:/WOW/world of warcraft 3.3.5a hd")
PORT = 8770
ROLE_VIEWS = ("tank", "heal", "ranged", "melee")
RECORDING_POOL = 31
WATCH_WINDOW_S = 600.0
WATCH_EVERY_S = 5.0

FPS = 30
WIDTH, HEIGHT = 2560, 1440
LIVE_WIDTH, LIVE_HEIGHT = 1280, 720
RAW_ENCODE = ("-c:v", "h264_nvenc", "-preset", "p5", "-rc", "vbr", "-cq", "19", "-b:v", "0", "-g", "60")
CLIP_ENCODE = ("-c:v", "h264_nvenc", "-preset", "p5", "-rc", "vbr", "-cq", "23", "-b:v", "0", "-g", "60")
LIVE_ENCODE = ("-c:v", "h264_nvenc", "-preset", "p4", "-b:v", "4M", "-g", "60")

OVERHEAD: dict[str, tuple[str, float]] = {
    "sartharion": ("3249,528.5,59,0", 55.0),
    "sindragosa": ("4421.5,2469.6,203.4,0", 70.0),
    "professor-putricide": ("4356,3227.5,389.4,4.7124", 62.0),
    "the-lich-king": ("511,-2114.5,840.9,1.5708", 75.0),
}
OVERHEAD_HEIGHT = 40.0
# same slot as RaidPov's VIEWS.overhead, the dots read its distance and pitch
OVERHEAD_VIEW = 4


class PovError(Exception):
    pass


def view_ok(view: str) -> bool:
    return view in ROLE_VIEWS or view == "overhead" or (view.startswith("bot:") and len(view) > 4)


def folder_name(boss: str, diff: str, stamp: str, view: str) -> str:
    return f"{boss}-{diff}-{stamp}-{view.replace(':', '-')}"


def parse_point(text: str) -> tuple[float, ...]:
    numbers = [part.strip() for part in text.split(",")]
    if len(numbers) in (3, 4) and all(re.fullmatch(r"-?\d+(?:\.\d+)?", n) for n in numbers):
        return tuple(float(n) for n in numbers)
    try:
        return tuple(geometry.anchor(text))
    except geometry.Unknown as exc:
        raise PovError(str(exc)) from None


def overhead_point(boss: str, at: str | None, height: float | None) -> tuple[tuple[float, ...] | None, float | None]:
    centre, table_height = OVERHEAD.get(boss, (None, None))
    centre = at or centre
    height = height if height is not None else table_height if table_height is not None else OVERHEAD_HEIGHT
    return (parse_point(centre) if centre else None), height


def watch_command(selector: str, camera: str, view: str, at: tuple[float, ...] | None = None,
                  height: float | None = None) -> str:
    parts = [".dc test watch", selector, f"camera={camera}"]
    if view == "overhead":
        parts.append("overhead")
        if at:
            parts.append("at=" + ",".join(f"{value:.2f}" for value in at))
        if height is not None:
            parts.append(f"height={height:g}")
    else:
        parts.append(f"seat={view[4:] if view.startswith('bot:') else view}")
    return " ".join(parts)


def server_busy(locks: pathlib.Path) -> str:
    lock = locks / "server"
    if not lock.is_dir():
        return ""
    try:
        owner = (lock / server.OWNER_FILE).read_text(encoding="utf-8").strip()
    except OSError:
        owner = ""
    if not owner:
        return "the server lock has no owner yet"
    return owner if "rebuild" in owner or "restart" in owner else ""


def windows_locked() -> bool:
    user32 = ctypes.windll.user32
    user32.OpenInputDesktop.restype = ctypes.c_void_p
    user32.SwitchDesktop.argtypes = [ctypes.c_void_p]
    user32.CloseDesktop.argtypes = [ctypes.c_void_p]
    desktop = user32.OpenInputDesktop(0, False, 0x0100)
    if not desktop:
        return True
    try:
        return not user32.SwitchDesktop(desktop)
    finally:
        user32.CloseDesktop(desktop)


def keep_awake(on: bool) -> None:
    continuous, system, display = 0x80000000, 0x1, 0x2
    ctypes.windll.kernel32.SetThreadExecutionState(continuous | ((system | display) if on else 0))


def roster_file(pool: str) -> pathlib.Path:
    return DC_RUNS_FILE.parent / f"dc_roster_{pool}.json"


def preflight(args, call: Callable[[str], str]) -> list[str]:
    problems = []
    busy = server_busy(args.locks)
    if busy:
        problems.append(f"the server is being rebuilt or restarted: {busy}")
    if not args.ffmpeg.is_file():
        problems.append(f"no ffmpeg at {args.ffmpeg}")
    if not roster_file(args.pool).is_file():
        problems.append(f"pool {args.pool} has no roster yet: create it per \"New pools\" in "
                        f"docs/systems/raid-test-runs.md, then `.dc test roster list {args.pool}`")
    if windows_locked():
        problems.append("Windows is locked, and a locked screen can't be captured")
    try:
        reply = call(f".dc test watch off camera={args.camera}")
    except soap.SoapError as exc:
        problems.append(f"SOAP doesn't answer: {exc}")
    else:
        if "GM account" in reply:
            problems.append(reply.strip())
        elif "Usage" in reply or "must be used in-game" in reply:
            problems.append("the running worldserver has no console camera yet: rebuild it with the current DC")
    return problems


@dataclass
class Raw:
    path: pathlib.Path
    t0_us: int
    start_s: float
    length_s: float

    def save(self) -> None:
        self.path.with_suffix(".json").write_text(json.dumps(
            {"t0_us": self.t0_us, "start_s": self.start_s, "length_s": self.length_s}), encoding="utf-8")


class Capture:
    def __init__(self, ffmpeg: pathlib.Path, hwnd: int, raw: pathlib.Path, live: pathlib.Path):
        self.ffmpeg, self.hwnd, self.raw, self.live = ffmpeg, hwnd, raw, live
        self.t0_us = 0
        self.proc: subprocess.Popen | None = None
        self.log = None

    def command(self, t0_us: int) -> list[str]:
        graph = (f"gfxcapture=hwnd={self.hwnd}:max_framerate={FPS}:capture_cursor=0:width={WIDTH}:height={HEIGHT}"
                 f":resize_mode=scale_aspect,setpts='(RTCTIME-{t0_us})/(TB*1000000)',hwdownload,format=bgra,"
                 f"split=2[raw][lv];[lv]scale={LIVE_WIDTH}:{LIVE_HEIGHT}[live]")
        return [str(self.ffmpeg), "-hide_banner", "-nostats", "-loglevel", "warning", "-filter_complex", graph,
                "-map", "[raw]", *RAW_ENCODE, "-y", str(self.raw),
                "-map", "[live]", *LIVE_ENCODE, "-f", "hls", "-hls_time", "2", "-hls_playlist_type", "event",
                "-y", str(self.live / "index.m3u8")]

    def start(self) -> None:
        self.live.mkdir(parents=True, exist_ok=True)
        self.t0_us = time.time_ns() // 1000
        self.log = self.raw.with_name("ffmpeg.log").open("wb")
        self.proc = subprocess.Popen(self.command(self.t0_us), stdin=subprocess.PIPE, stdout=self.log,
                                     stderr=subprocess.STDOUT)

    def running(self) -> bool:
        return self.proc is not None and self.proc.poll() is None

    def stop(self, timeout_s: float = 120.0) -> int:
        if self.proc is None:
            return 0
        try:
            # q, never a kill: a killed ffmpeg leaves an mkv no player opens
            self.proc.stdin.write(b"q")
            self.proc.stdin.close()
        except OSError:
            pass
        try:
            return self.proc.wait(timeout_s)
        except subprocess.TimeoutExpired:
            self.proc.kill()
            return self.proc.wait()
        finally:
            self.log.close()


def probe(ffmpeg: pathlib.Path, path: pathlib.Path, run=subprocess.run) -> tuple[float, float]:
    out = run([str(ffmpeg.with_name("ffprobe.exe")), "-v", "error", "-show_entries", "format=start_time,duration",
               "-of", "json", str(path)], capture_output=True, text=True, check=True)
    fmt = json.loads(out.stdout)["format"]
    return float(fmt.get("start_time") or 0.0), float(fmt.get("duration") or 0.0)


def clear_live(live: pathlib.Path) -> None:
    (live / "index.m3u8").unlink(missing_ok=True)
    shutil.rmtree(live, ignore_errors=True)


def container_offset_ms(run=subprocess.run, now: Callable[[], float] = time.time, samples: int = 5) -> int:
    best = None
    for _ in range(samples):
        before = now()
        out = run(["docker", "exec", server.CONTAINER, "date", "+%s%3N"], capture_output=True, text=True,
                  check=True, timeout=30)
        after = now()
        estimate = int(out.stdout.strip()) - (before + after) * 500
        if best is None or after - before < best[0]:
            best = (after - before, estimate)
    return int(round(best[1]))


def clip_seek(raw: Raw, pull_ts_ms: int, offset_ms: int, clip_from: int, clip_to: int) -> tuple[float, float, int]:
    host_from_ms = pull_ts_ms - offset_ms + clip_from
    # -ss counts from the file's first frame, not from t0
    seek = (host_from_ms * 1000 - raw.t0_us) / 1e6 - raw.start_s
    if seek < 0:
        clip_from += int(round(-seek * 1000))
        seek = 0.0
    return seek, max(0.0, (clip_to - clip_from) / 1000), clip_from


def place_camera(call: Callable[[str], str], command: str, clock: Callable[[], float],
                 sleep: Callable[[float], None], window_s: float = WATCH_WINDOW_S) -> str:
    deadline = clock() + window_s
    while True:
        try:
            reply = call(command)
        except soap.SoapUnavailable as exc:
            reply = str(exc)
        if "Watching" in reply:
            return reply
        if any(marker in reply for marker in ("No camera character", "GM account", "Usage")):
            raise PovError(reply.strip())
        if clock() >= deadline:
            raise PovError(f"camera not placed after {window_s:.0f} s: {reply.strip()}")
        sleep(WATCH_EVERY_S)


@dataclass
class PullClip:
    number: int
    trace: pathlib.Path
    outcome: str
    progress: str
    clip_from: int
    seek: float
    length: float


def spawn_point(trace: Trace, query=wowclient.query) -> tuple[float, ...] | None:
    entries = [trace.entries[guid] for guid in overhead.main_bosses(trace) if guid in trace.entries]
    if not entries:
        return None
    try:
        rows = query("SELECT position_x, position_y, position_z, orientation FROM acore_world.creature "
                     f"WHERE id = {int(entries[0])} AND map = {int(trace.header.get('map', 0))} LIMIT 1")
    except ClientError:
        return None
    return tuple(float(value) for value in rows[0]) if rows and len(rows[0]) == 4 else None


def overhead_camera(trace: Trace, at: tuple[float, ...] | None, height: float,
                    saved: tuple[float, float] | None, query=wowclient.query) -> overhead.Camera | None:
    point = at or spawn_point(trace, query)
    if point is None or saved is None:
        return None
    distance, pitch = saved
    return overhead.Camera(point[0], point[1], point[2] + height, point[3] if len(point) > 3 else 0.0,
                           distance, math.radians(pitch))


def saved_overhead_view(client: pathlib.Path, camera: str,
                        account_of=wowclient.camera_account) -> tuple[float, float] | None:
    try:
        account = account_of(camera)
    except ClientError:
        return None
    return wowclient.saved_view(client, account, OVERHEAD_VIEW)


def write_subs(folder: pathlib.Path, stem: str, trace: Trace, clip_from: int, clip_to: int,
               camera: overhead.Camera | None = None) -> None:
    cue_list = subtitles.cues(trace, clip_from, clip_to)
    if camera:
        cue_list += overhead.cues(trace, camera, clip_from, clip_to)
    (folder / f"{stem}.ass").write_text(subtitles.ass(cue_list), encoding="utf-8")
    (folder / f"{stem}.chapters.txt").write_text(
        subtitles.ffmetadata(subtitles.chapters(trace, clip_from), clip_to - clip_from), encoding="utf-8")


def mux_command(ffmpeg: pathlib.Path, stem: str, seek: float, length: float, raw_name: str) -> list[str]:
    return [str(ffmpeg), "-hide_banner", "-loglevel", "error", "-y", "-ss", f"{seek:.3f}", "-i", raw_name,
            "-i", f"{stem}.ass", "-i", f"{stem}.chapters.txt", "-t", f"{length:.3f}",
            "-map", "0:v", "-map", "1:s", "-map_metadata", "2", "-map_chapters", "2", *CLIP_ENCODE,
            "-c:s", "copy", "-metadata:s:s:0", "title=Raid POV", "-disposition:s:0", "default", f"{stem}.mkv"]


def burn_command(ffmpeg: pathlib.Path, stem: str, source: str, out: str, seek: float = 0.0,
                 length: float = 0.0) -> list[str]:
    cut = ["-ss", f"{seek:.3f}"] if seek else []
    span = ["-t", f"{length:.3f}"] if length else []
    return [str(ffmpeg), "-hide_banner", "-loglevel", "error", "-y", *cut, "-i", source,
            "-i", f"{stem}.chapters.txt", *span, "-map", "0:v", "-map_metadata", "1", "-map_chapters", "1",
            "-vf", f"ass={stem}.ass", *CLIP_ENCODE, "-movflags", "+faststart", out]


def cut_pull(args, folder: pathlib.Path, raw: Raw, offset_ms: int, number: int, trace_path: pathlib.Path,
             outcome: str, progress: str, camera: overhead.Camera | None = None,
             run=subprocess.run) -> PullClip:
    trace = Trace(trace_path)
    clip_from, clip_to = subtitles.clip_window(trace)
    seek, length, clip_from = clip_seek(raw, int(trace.header["ts"]), offset_ms, clip_from, clip_to)
    if length <= 0:
        raise PovError(f"pull {number} lies outside the capture")
    stem = f"pull{number}"
    write_subs(folder, stem, trace, clip_from, clip_to, camera)
    run(mux_command(args.ffmpeg, stem, seek, length, raw.path.name), cwd=folder, check=True, capture_output=True)
    run(burn_command(args.ffmpeg, stem, raw.path.name, f"{stem}.mp4", seek, length), cwd=folder, check=True,
        capture_output=True)
    return PullClip(number, trace_path, outcome, progress, clip_from, seek, length)


def pull_entry(clip: PullClip) -> dict:
    trace = Trace(clip.trace)
    spans = subtitles.camera_spans(trace)
    camera = [[subtitles.video_clock(max(0, t - clip.clip_from)), trace.name(guid) if guid else "overhead"]
              for t, guid in spans]
    deaths = [[subtitles.video_clock(d.at), d.name, d.role, d.cause]
              for d in subtitles.deaths(trace, clip.clip_from) if d.at >= 0]
    return {
        "file": f"pull{clip.number}.mkv",
        "mp4": f"pull{clip.number}.mp4",
        "number": clip.number,
        "outcome": clip.outcome,
        "progress": clip.progress,
        "length": subtitles.video_clock(int(clip.length * 1000)),
        "camera": camera,
        "deaths": deaths,
        "trace": str(clip.trace),
        "clip_from": clip.clip_from,
        "seek": clip.seek,
    }


def index_markdown(info: dict) -> str:
    out = [f"# {info['title']}", "", f"Run {info['run']}, pool {info['pool']}, scenario {info['scenario']}, "
           f"recorded {info['date']}.", ""]
    for pull in info["pulls"]:
        result = pull["outcome"] + (f", {pull['progress']}" if pull["progress"] else "")
        out += [f"## Pull {pull['number']}: {result}", ""]
        camera = ", ".join(f"{at} {who}" for at, who in pull["camera"]) or "no camera note in the trace"
        out += [f"Video {pull['file']} ({pull['length']}). Camera: {camera}.", ""]
        if pull["deaths"]:
            out += ["| Video | Died | Role | Cause |", "|---|---|---|---|"]
            out += [f"| {at} | {name} | {role} | {cause} |" for at, name, role, cause in pull["deaths"]]
            out.append("")
    if info.get("problems"):
        out += ["## Problems", ""] + [f"- {problem}" for problem in info["problems"]] + [""]
    return "\n".join(out)


def record_view(args, call: Callable[[str], str], view: str, hwnd: int,
                saved: tuple[float, float] | None = None) -> int:
    stamp = datetime.datetime.now().strftime("%Y%m%d-%H%M")
    folder = args.out / folder_name(args.boss, args.diff, stamp, view)
    folder.mkdir(parents=True, exist_ok=False)
    print(f"{view}: recording into {folder}", file=sys.stderr)

    at, height = overhead_point(args.boss, args.at, args.height) if view == "overhead" else (None, None)
    run_id = dc.start_run(call, dc.start_command(args.scenario, args.pool, args.diff, args.pulls), time.monotonic,
                          time.sleep, unavailable=(soap.SoapUnavailable,))
    print(f"{view}: run {run_id} started", file=sys.stderr)

    capture = Capture(args.ffmpeg, hwnd, folder / "raw.mkv", args.out / LIVE_DIR)
    problems: list[str] = []
    try:
        reply = place_camera(call, watch_command(run_id, args.camera, view, at, height), time.monotonic, time.sleep)
        print(f"{view}: {reply.strip().splitlines()[0]}", file=sys.stderr)
        capture.start()
        runs = dc.wait_runs(call, [run_id], lambda: dc.read_log(DC_RUNS_FILE), time.monotonic, time.sleep,
                            unavailable=(soap.SoapUnavailable,))
    except (PovError, dc.DcError) as exc:
        problems.append(str(exc))
        runs = {}
        try:
            call(dc.stop_command(run_id))
        except soap.SoapError as stop_exc:
            problems.append(f"stopping {run_id} failed: {stop_exc}")
    finally:
        try:
            call(f".dc test watch off camera={args.camera}")
        except soap.SoapError as exc:
            problems.append(f"watch off failed: {exc}")
        if capture.running():
            code = capture.stop()
            if code:
                problems.append(f"ffmpeg exited {code}, see ffmpeg.log")
        clear_live(args.out / LIVE_DIR)

    if not capture.raw.is_file():
        try:
            folder.rmdir()
        except OSError:
            pass
        print(f"{view}: nothing recorded: {'; '.join(problems)}", file=sys.stderr)
        return 3

    start_s, length_s = probe(args.ffmpeg, capture.raw)
    raw = Raw(capture.raw, capture.t0_us, start_s, length_s)
    raw.save()

    run = runs.get(run_id)
    clips: list[PullClip] = []
    camera = None
    if run is None:
        problems.append(f"run {run_id} wrote no record")
    else:
        time.sleep(SETTLE_S)
        offset_ms = container_offset_ms()
        rows = rows_for_run("pov", run, Corpus(args.boss))
        traced = [row for row in rows if row.trace is not None]
        if view == "overhead" and traced:
            camera = overhead_camera(Trace(traced[0].trace.path), at, height, saved)
            if camera is None:
                print(f"{view}: no bot marks, the boss spawn or the saved overhead view is unknown", file=sys.stderr)
        for row in rows:
            if row.trace is None:
                problems.append(f"pull {row.number} has no trace")
                continue
            try:
                clips.append(cut_pull(args, folder, raw, offset_ms, row.number, row.trace.path, row.trace.outcome,
                                      row.trace.progress_text, camera))
            except (PovError, subprocess.CalledProcessError, OSError, ValueError) as exc:
                detail = exc.stderr.strip() if isinstance(exc, subprocess.CalledProcessError) and exc.stderr else exc
                problems.append(f"pull {row.number}: {detail}")

    info = {
        "title": f"{args.boss} {args.diff}, {view} view",
        "boss": args.boss, "diff": args.diff, "view": view, "date": stamp, "run": run_id, "pool": args.pool,
        "scenario": args.scenario, "camera": args.camera, "pulls": [pull_entry(clip) for clip in clips],
        "problems": problems,
    }
    if camera:
        info["overhead"] = asdict(camera)
    (folder / "index.json").write_text(json.dumps(info, indent=1), encoding="utf-8")
    (folder / "index.md").write_text(index_markdown(info), encoding="utf-8")

    if clips and not problems:
        capture.raw.unlink()
        capture.raw.with_suffix(".json").unlink(missing_ok=True)
    print(f"{view}: {len(clips)} pull(s) cut" + (f", kept raw.mkv: {'; '.join(problems)}" if problems else ""),
          file=sys.stderr)
    return 0 if clips and not problems else 3


def record(args) -> int:
    try:
        call = soap.Client()
    except soap.SoapError as exc:
        print(f"refused: {exc}", file=sys.stderr)
        return 2
    problems = preflight(args, call)
    if problems:
        for problem in problems:
            print(f"refused: {problem}", file=sys.stderr)
        return 2

    lock = server.ServerLock(args.locks / RECORDING,
                             server.owner_text(f"raid pov recording: {args.boss} {','.join(args.views)}"))
    try:
        lock.acquire()
    except server.LockHeld as exc:
        print(f"refused: a recording is already running: {exc.owner}", file=sys.stderr)
        return 2
    try:
        # check again now ours is up: window.sh takes the server lock first, then waits on ours
        busy = server_busy(args.locks)
        if busy:
            print(f"refused: the server is being rebuilt or restarted: {busy}", file=sys.stderr)
            return 2
        keep_awake(True)
        session = wowclient.bring_up(args.camera, args.wow, (WIDTH, HEIGHT), CORE,
                                     log=lambda line: print(line, file=sys.stderr))
        try:
            saved = saved_overhead_view(args.wow, args.camera) if "overhead" in args.views else None
            code = 0
            for view in args.views:
                code = max(code, record_view(args, call, view, session.hwnd, saved))
            return code
        finally:
            wowclient.close(session)
    finally:
        keep_awake(False)
        lock.release()


def ask_password(prompt: str) -> str:
    import tkinter
    from tkinter import simpledialog

    root = tkinter.Tk()
    root.withdraw()
    root.attributes("-topmost", True)
    try:
        return simpledialog.askstring("Raid POV camera", prompt, show="*", parent=root) or ""
    finally:
        root.destroy()


def camera_setup(args) -> int:
    account = wowclient.camera_account(args.camera)
    prompt = f"Password of the WoW account {account}, which {args.camera} is on:"
    for _ in range(3):
        password = ask_password(prompt)
        if not password:
            print("refused: no password given", file=sys.stderr)
            return 2
        if wowclient.password_matches(account, password):
            break
        prompt = f"That is not {account}'s password. Try again:"
    else:
        print(f"refused: three wrong passwords for {account}", file=sys.stderr)
        return 2
    wowclient.save_credentials(account, password)
    print(f"stored {account}'s password, readable only by this Windows user")

    lock = server.ServerLock(args.locks / "server", "")
    if lock.path.is_dir():
        print(f"skipped the trial login while the server lock is held: {lock.read_owner() or 'no owner yet'}")
        return 0
    session = wowclient.bring_up(args.camera, args.wow, (WIDTH, HEIGHT), CORE)
    wowclient.close(session)
    print(f"trial login worked: {args.camera} logged in and out")
    return 0


def stored_camera(info: dict, args) -> overhead.Camera | None:
    if info.get("view") != "overhead" or not info["pulls"]:
        return None
    if info.get("overhead"):
        return overhead.Camera(**info["overhead"])
    camera = info.get("camera") or args.camera
    if not camera:
        print("no bot marks: this recording names no camera, pass --camera", file=sys.stderr)
        return None
    at, height = overhead_point(info["boss"], None, None)
    found = overhead_camera(Trace(pathlib.Path(info["pulls"][0]["trace"])), at, height,
                            saved_overhead_view(args.wow, camera))
    if found:
        info["overhead"] = asdict(found)
    return found


def resub(args) -> int:
    info_path = args.folder / "index.json"
    info = json.loads(info_path.read_text(encoding="utf-8"))
    camera = stored_camera(info, args)
    for pull in info["pulls"]:
        stem = f"pull{pull['number']}"
        trace = Trace(pathlib.Path(pull["trace"]))
        _, clip_to = subtitles.clip_window(trace)
        write_subs(args.folder, stem, trace, pull["clip_from"], clip_to, camera)
        video = args.folder / pull["file"]
        temp = video.with_name(f"{stem}.resub.mkv")
        subprocess.run([str(args.ffmpeg), "-hide_banner", "-loglevel", "error", "-y", "-i", video.name,
                        "-i", f"{stem}.ass", "-i", f"{stem}.chapters.txt", "-map", "0:v", "-map", "1:s",
                        "-map_metadata", "2", "-map_chapters", "2", "-c", "copy", "-metadata:s:s:0",
                        "title=Raid POV", "-disposition:s:0", "default", temp.name],
                       cwd=args.folder, check=True)
        temp.replace(video)
        burnt = video.with_name(f"{stem}.resub.mp4")
        subprocess.run(burn_command(args.ffmpeg, stem, video.name, burnt.name), cwd=args.folder, check=True)
        burnt.replace(video.with_suffix(".mp4"))
        fresh = pull_entry(PullClip(pull["number"], pathlib.Path(pull["trace"]), pull["outcome"], pull["progress"],
                                    pull["clip_from"], pull["seek"], 0.0))
        pull.update(camera=fresh["camera"], deaths=fresh["deaths"], mp4=fresh["mp4"])
    info_path.write_text(json.dumps(info, indent=1), encoding="utf-8")
    (args.folder / "index.md").write_text(index_markdown(info), encoding="utf-8")
    return 0


def parse_range(header: str, size: int) -> tuple[int, int] | None:
    found = re.fullmatch(r"\s*bytes=(\d*)-(\d*)\s*", header)
    if not found or not (found.group(1) or found.group(2)):
        raise ValueError(header)
    if found.group(1):
        start = int(found.group(1))
        end = int(found.group(2)) if found.group(2) else size - 1
    else:
        tail = int(found.group(2))
        if tail == 0:
            return None
        start, end = max(0, size - tail), size - 1
    end = min(end, size - 1)
    if start >= size or start > end:
        return None
    return start, end


def vlc_link(url: str) -> str:
    return "vlc-x-callback://x-callback-url/stream?url=" + urllib.parse.quote(url, safe="")


def recordings(root: pathlib.Path) -> list[tuple[pathlib.Path, dict]]:
    folders = [f for f in root.iterdir() if f.is_dir() and not f.name.startswith("_")] if root.is_dir() else []
    found = []
    for folder in folders:
        try:
            found.append((folder, json.loads((folder / "index.json").read_text(encoding="utf-8"))))
        except (OSError, ValueError):
            continue
    return sorted(found, key=lambda item: (item[1].get("date", ""), item[0].name), reverse=True)


def boss_name(slug: str) -> str:
    return " ".join(word.capitalize() for word in slug.split("-")) or "Other"


def when(stamp: str) -> str:
    try:
        return datetime.datetime.strptime(stamp, "%Y%m%d-%H%M").strftime("%a %d %b %H:%M")
    except ValueError:
        return stamp


def page(root: pathlib.Path, base: str, boss: str | None = None) -> str:
    title = "Raid POV" if boss is None else f"Raid POV: {boss_name(boss)}"
    out = ["<!doctype html><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'>",
           f"<title>{html.escape(title)}</title><style>body{{font:16px -apple-system,sans-serif;margin:1em;"
           "max-width:60em}a.play{display:inline-block;padding:.4em .8em;background:#246;color:#fff;"
           "border-radius:.4em;text-decoration:none;margin:.2em 0}li{margin:.3em 0}.live{background:#a22}</style>"]
    found = recordings(root)
    if boss is None:
        out.append("<h1>Raid POV</h1>")
        live = root / LIVE_DIR / "index.m3u8"
        if live.is_file():
            url = f"{base}/{LIVE_DIR}/index.m3u8"
            out.append(f"<p><b>Live now</b> <a class='play live' href='{html.escape(vlc_link(url))}'>Play in VLC</a>"
                       f" <a href='{html.escape(url)}'>Safari</a></p>")
        bosses: dict[str, list[dict]] = {}
        for _, info in found:
            bosses.setdefault(info.get("boss", ""), []).append(info)
        out.append("<ul>" + "".join(
            f"<li><a href='/?boss={html.escape(urllib.parse.quote(slug))}'>{html.escape(boss_name(slug))}</a>"
            f" &middot; {len(infos)} video{'s' if len(infos) > 1 else ''}, newest"
            f" {html.escape(when(infos[0].get('date', '')))}</li>"
            for slug, infos in bosses.items()) + "</ul>" if bosses else "<p>No recordings yet.</p>")
        return "".join(out)

    out.append(f"<p><a href='/'>All bosses</a></p><h1>{html.escape(boss_name(boss))}</h1>")
    shown = [(folder, info) for folder, info in found if info.get("boss", "") == boss]
    if not shown:
        out.append("<p>No recordings of this boss.</p>")
    for folder, info in shown:
        heading = (f"{info['diff']}, {info['view']} view" if info.get("diff") and info.get("view")
                   else info.get("title", folder.name))
        out.append(f"<h2>{html.escape(heading)}</h2><p>{html.escape(when(info.get('date', '')))}"
                   f" &middot; {html.escape(info.get('run', ''))}</p>")
        for pull in info.get("pulls", []):
            result = pull["outcome"] + (f", {pull['progress']}" if pull.get("progress") else "")
            out.append(f"<h3>Pull {pull['number']}: {html.escape(result)} ({html.escape(pull['length'])})</h3>")
            if pull.get("mp4"):
                url = f"{base}/{urllib.parse.quote(folder.name)}/{urllib.parse.quote(pull['mp4'])}"
                out.append(f"<a class=play href='{html.escape(url)}'>Play</a>"
                           f" <a href='{html.escape(vlc_link(url))}'>in VLC</a>")
            else:
                url = f"{base}/{urllib.parse.quote(folder.name)}/{urllib.parse.quote(pull['file'])}"
                out.append(f"<a class=play href='{html.escape(vlc_link(url))}'>Play in VLC</a>")
            if pull.get("deaths"):
                out.append("<ul>" + "".join(
                    f"<li>{html.escape(at)} {html.escape(name)} ({html.escape(role)}): {html.escape(cause)}</li>"
                    for at, name, role, cause in pull["deaths"]) + "</ul>")
        for problem in info.get("problems", []):
            out.append(f"<p>Problem: {html.escape(problem)}</p>")
    return "".join(out)


class Handler(http.server.SimpleHTTPRequestHandler):
    root = OUT_ROOT

    def __init__(self, *args, **kwargs):
        self.remaining: int | None = None
        super().__init__(*args, directory=str(self.root), **kwargs)

    def log_message(self, format, *args):
        pass

    def do_POST(self):
        self.send_error(405)

    do_PUT = do_DELETE = do_POST

    def translate_path(self, path: str) -> str:
        resolved = pathlib.Path(super().translate_path(path)).resolve()
        root = pathlib.Path(self.root).resolve()
        if resolved != root and root not in resolved.parents:
            return str(root / "__refused__")
        return str(resolved)

    def end_headers(self):
        self.send_header("Accept-Ranges", "bytes")
        super().end_headers()

    def send_head(self):
        self.remaining = None
        parts = urllib.parse.urlsplit(self.path)
        if parts.path in ("", "/", "/index.html"):
            boss = urllib.parse.parse_qs(parts.query).get("boss", [None])[0]
            body = page(pathlib.Path(self.root), f"http://{self.headers.get('Host', f'localhost:{PORT}')}",
                        boss).encode()
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            return _Bytes(body)

        path = self.translate_path(self.path)
        header = self.headers.get("Range")
        if not header or os.path.isdir(path):
            return super().send_head()
        try:
            handle = open(path, "rb")
        except OSError:
            self.send_error(404)
            return None
        size = os.fstat(handle.fileno()).st_size
        try:
            span = parse_range(header, size)
        except ValueError:
            handle.close()
            return super().send_head()
        if span is None:
            handle.close()
            self.send_response(416)
            self.send_header("Content-Range", f"bytes */{size}")
            self.send_header("Content-Length", "0")
            self.end_headers()
            return None
        start, end = span
        self.send_response(206)
        self.send_header("Content-Type", self.guess_type(path))
        self.send_header("Content-Range", f"bytes {start}-{end}/{size}")
        self.send_header("Content-Length", str(end - start + 1))
        self.end_headers()
        handle.seek(start)
        self.remaining = end - start + 1
        return handle

    def copyfile(self, source, outputfile):
        if self.remaining is None:
            return super().copyfile(source, outputfile)
        while self.remaining > 0:
            chunk = source.read(min(1 << 16, self.remaining))
            if not chunk:
                break
            outputfile.write(chunk)
            self.remaining -= len(chunk)


class _Bytes:
    def __init__(self, data: bytes):
        self.data = data

    def read(self, size: int = -1) -> bytes:
        data, self.data = (self.data, b"") if size < 0 else (self.data[:size], self.data[size:])
        return data

    def close(self) -> None:
        pass


class Server(http.server.ThreadingHTTPServer):
    daemon_threads = True

    def handle_error(self, request, client_address):
        if sys.exc_info()[0] in (ConnectionResetError, ConnectionAbortedError, BrokenPipeError):
            return
        if sys.stderr:
            super().handle_error(request, client_address)


def make_server(root: pathlib.Path, port: int, host: str = "") -> socketserver.TCPServer:
    handler = type("RootHandler", (Handler,), {"root": root})
    return Server((host, port), handler)


def serve(args) -> int:
    args.out.mkdir(parents=True, exist_ok=True)
    with make_server(args.out, args.port) as httpd:
        httpd.serve_forever()
    return 0


def startup(args) -> int:
    pythonw = pathlib.Path(sys.executable).with_name("pythonw.exe")
    script = pathlib.Path(__file__).resolve()
    link = pathlib.Path(os.environ["APPDATA"]) / "Microsoft/Windows/Start Menu/Programs/Startup/raid-pov server.lnk"
    command = (f"$s = (New-Object -ComObject WScript.Shell).CreateShortcut('{link}'); "
               f"$s.TargetPath = '{pythonw}'; $s.Arguments = '\"{script}\" serve'; "
               f"$s.WorkingDirectory = '{script.parent}'; $s.WindowStyle = 7; $s.Save()")
    subprocess.run(["powershell", "-NoProfile", "-Command", command], check=True)
    print(f"created {link}")
    return 0


def views_arg(text: str) -> list[str]:
    views = [view.strip() for view in text.split(",") if view.strip()]
    bad = [view for view in views if not view_ok(view)]
    if not views or bad:
        raise argparse.ArgumentTypeError(f"views are {', '.join(ROLE_VIEWS)}, overhead or bot:<Name>; "
                                         f"got {', '.join(bad) or 'none'}")
    return views


def parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Film raid pulls from a bot's view or from above, with trace "
                                                 "subtitles, and serve the videos to VLC on the iPad.")
    commands = parser.add_subparsers(dest="command", required=True)

    rec = commands.add_parser("record", help="one DC run per view on the raid's recording pool, cut per pull")
    rec.add_argument("--boss", required=True, help="boss slug, as in the trace names: lord-marrowgar")
    rec.add_argument("--scenario", required=True, help="DC scenario row: icc-marrowgar")
    rec.add_argument("--raid", required=True, choices=dc.RAIDS)
    rec.add_argument("--camera", required=True,
                     help="the camera character on a GM account; a client is started and logged in when it is offline")
    rec.add_argument("--views", type=views_arg, default=["heal"],
                     help="comma list of tank, heal, ranged, melee, overhead, bot:<Name>; one run each")
    rec.add_argument("--diff", choices=dc.DIFFS)
    rec.add_argument("--pool", help=f"default <raid>{RECORDING_POOL}")
    rec.add_argument("--pulls", type=int, default=1)
    rec.add_argument("--at", help="overhead centre: an anchor name or x,y,z[,o]")
    rec.add_argument("--height", type=float, help="overhead height above the centre, default 40")

    sub = commands.add_parser("subs", help="rewrite a recording's subtitles, chapters and MP4 from its traces")
    sub.add_argument("folder", type=pathlib.Path)
    sub.add_argument("--camera", help="the camera character, for an overhead recording whose index names none")
    sub.add_argument("--wow", type=pathlib.Path, default=WOW_CLIENT, help="the 3.3.5a client's folder")

    srv = commands.add_parser("serve", help="read-only web server for the iPad")
    srv.add_argument("--port", type=int, default=PORT)

    commands.add_parser("startup", help="start `serve` at every login, through the Startup folder")

    cam = commands.add_parser("camera-setup", help="store the camera account's password once, then try a login")
    cam.add_argument("--camera", required=True)

    for each in (rec, sub, srv):
        each.add_argument("--out", type=pathlib.Path, default=OUT_ROOT)
        each.add_argument("--ffmpeg", type=pathlib.Path, default=FFMPEG)
    for each in (rec, cam):
        each.add_argument("--wow", type=pathlib.Path, default=WOW_CLIENT, help="the 3.3.5a client's folder")
        each.add_argument("--locks", type=pathlib.Path, default=LOCKS)

    args = parser.parse_args(argv)
    if args.command == "record":
        args.diff = args.diff or DEFAULT_DIFF[args.raid]
        args.pool = args.pool or f"{args.raid}{RECORDING_POOL}"
        if not dc.valid_pool(args.pool):
            parser.error(f"bad pool name {args.pool}")
    if args.command == "subs":
        args.folder = args.folder if args.folder.is_absolute() else args.out / args.folder
    return args


def main(argv: list[str]) -> int:
    args = parse_args(argv)
    commands = {"record": record, "subs": resub, "serve": serve, "startup": startup, "camera-setup": camera_setup}
    try:
        return commands[args.command](args)
    except (PovError, ClientError) as exc:
        print(f"refused: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
