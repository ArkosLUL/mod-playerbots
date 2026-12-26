#!/usr/bin/env python3
from __future__ import annotations

import argparse
import contextlib
import ctypes
import datetime
import itertools
import json
import math
import pathlib
import re
import shutil
import subprocess
import sys
import time
from dataclasses import asdict, dataclass, field
from typing import Callable

import dc
import eyefit
import retention
import server
import soap
import specicons
import wowclient
from pools import DEFAULT_DIFF, diff_refusal, pool_name, rows_for_run
from povserve import LIVE_DIR, LIVE_TITLE, OUT_ROOT
from pulls import Corpus
from raidobs import geometry, overhead, subtitles
from raidobs.trace import Trace
from raidtest import CORE, DC_RUNS_FILE, SETTLE_S
from wowclient import ClientError

LOCKS = server.LOCK_DIR.parent
RECORDING = "recording-"
FFMPEG = pathlib.Path("A:/Whisper/ffmpeg/bin/ffmpeg.exe")
WOW_CLIENT = pathlib.Path("A:/WOW/world of warcraft 3.3.5a hd")
ROLE_VIEWS = ("tank", "heal", "ranged", "melee")
RECORDING_POOL = 31
WATCH_WINDOW_S = 600.0
WATCH_EVERY_S = 5.0
STILL_S = 10

FPS = 30
WIDTH, HEIGHT = 2560, 1440
LIVE_WIDTH, LIVE_HEIGHT = 1280, 720
RAW_ENCODE = ("-c:v", "h264_nvenc", "-preset", "p5", "-rc", "vbr", "-cq", "19", "-b:v", "0", "-g", "60")
CLIP_ENCODE = ("-c:v", "h264_nvenc", "-preset", "p5", "-rc", "vbr", "-cq", "23", "-b:v", "0", "-g", "60")
LIVE_ENCODE = ("-c:v", "h264_nvenc", "-preset", "p4", "-b:v", "4M", "-g", "60")

OVERHEAD: dict[str, tuple[str, float]] = {
    "sartharion": ("3249,528.5,59,0", 55.0),
    "iron-assembly": ("1590,122,427.3,1.5708", 55.0),
    "lord-marrowgar": ("-384,2213,42,0", 58.0),
    "lady-deathwhisper": ("-598,2212,50.1,1.5708", 75.0),
    "icecrown-gunship-battle": ("-380,2034,466.8,0", 49.0),
    "deathbringer-saurfang": ("-502,2211.3,540.6,4.7124", 43.0),
    "festergut": ("4260.6,3122.3,360.4,1.5708", 34.0),
    "rotface": ("4416,3152,360.4,1.0472", 54.0),
    "professor-putricide": ("4363,3221,389.4,4.7124", 85.0),
    "blood-prince-council": ("4679,2766,362.3,1.5708", 49.0),
    "blood-queen-lana-thel": ("4594,2771,400.1,1.5708", 29.0),
    "valithria-dreamwalker": ("4204,2484,364.9,0", 55.0),
    "sindragosa": ("4446.5,2473,203.4,0", 53.0),
    "the-lich-king": ("503,-2122.5,840.9,0", 95.0),
    "malygos": ("754,1300.5,266.2,0", 80.0),
    "halion": ("3156,533.3,72.9,0", 62.0),
}
OVERHEAD_HEIGHT = 40.0
# same slot as RaidPov's VIEWS.overhead, the bot marks read its distance, pitch and yaw
OVERHEAD_VIEW = 4
FIRST_ICON = 2
MARK_LEAD_MS = 100

Marks = list[tuple[str, pathlib.Path]]


class PovError(Exception):
    pass


def view_ok(view: str) -> bool:
    return view in ROLE_VIEWS or view == "overhead" or (view.startswith("bot:") and len(view) > 4)


def folder_name(boss: str, diff: str, stamp: str, view: str) -> str:
    return f"{boss}-{diff}-{stamp}-{view.replace(':', '-')}"


def new_folder(root: pathlib.Path, name: str) -> pathlib.Path:
    for number in itertools.count(1):
        folder = root / (name if number == 1 else f"{name}-{number}")
        try:
            folder.mkdir(parents=True)
            return folder
        except FileExistsError:
            continue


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
    return owner if "rebuild for" in owner or "restart for" in owner else ""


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


def container_offset_ms(popen=subprocess.Popen, now: Callable[[], float] = time.time, samples: int = 15) -> int:
    best = None
    # one shell for all of them, a docker exec per reading is about 70 ms off from starting up
    with popen(["docker", "exec", "-i", server.CONTAINER, "sh", "-c", "while read _; do date +%s%3N; done"],
               stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True, bufsize=1) as shell:
        for _ in range(samples):
            before = now()
            shell.stdin.write("\n")
            shell.stdin.flush()
            reply = shell.stdout.readline().strip()
            after = now()
            if not reply:
                raise PovError("the server container gave no clock reading")
            estimate = int(reply) - (before + after) * 500
            if best is None or after - before < best[0]:
                best = (after - before, estimate)
        shell.stdin.close()
    return int(round(best[1]))


def trace_start_ms(trace: Trace) -> int:
    start = int(trace.header["ts"])
    if start % 1000 or not trace.records:
        return start
    closed = trace.path.stat().st_mtime * 1000
    return start + min(999, max(0, round(closed - start - trace.records[-1].get("t", 0))))


def clip_seek(raw: Raw, pull_ts_ms: int, offset_ms: int, clip_from: int, clip_to: int) -> tuple[float, float, int]:
    host_from_ms = pull_ts_ms - offset_ms + clip_from
    # -ss counts from the file's first frame, not from t0
    seek = (host_from_ms * 1000 - raw.t0_us) / 1e6 - raw.start_s
    if seek < 0:
        clip_from += int(round(-seek * 1000))
        seek = 0.0
    return seek, max(0.0, (clip_to - clip_from) / 1000), clip_from


def place_camera(call: Callable[[str], str], camera: str, command: str, clock: Callable[[], float],
                 sleep: Callable[[float], None], window_s: float = WATCH_WINDOW_S) -> str:
    deadline = clock() + window_s
    while True:
        try:
            # its body stands in the arena and can die there, and a dead one gets "Watching" but no camera
            call(f".revive {camera}")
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


def watching_sleep(call: Callable[[str], str], camera: str, command: str,
                   sleep: Callable[[float], None]) -> Callable[[float], None]:
    def rest(seconds: float) -> None:
        while seconds > 0:
            sleep(min(seconds, WATCH_EVERY_S))
            seconds -= WATCH_EVERY_S
            with contextlib.suppress(soap.SoapError):
                call(f".revive {camera}")
                call(command)
    return rest


@dataclass
class PullClip:
    number: int
    trace: pathlib.Path
    outcome: str
    progress: str
    clip_from: int
    seek: float
    length: float
    still: list[tuple[float, float]] = field(default_factory=list)
    start_ms: int = 0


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
                    saved: tuple[float, float, float] | None, query=wowclient.query) -> overhead.Camera | None:
    point = at or spawn_point(trace, query)
    if point is None or saved is None:
        return None
    distance, pitch, yaw = saved
    return overhead.Camera(point[0], point[1], point[2] + height, point[3] if len(point) > 3 else 0.0,
                           distance, math.radians(pitch), math.radians(yaw))


def fit_camera(camera: overhead.Camera, folder: pathlib.Path, pulls: list[tuple[int, pathlib.Path, int]],
               fit=eyefit.fitted) -> overhead.Camera:
    why = "no pull"
    for number, trace_path, clip_from in pulls:
        try:
            found = fit(camera, Trace(trace_path), folder / f"pull{number}.mkv", clip_from)
        except eyefit.FitError as exc:
            why = str(exc)
            continue
        if found.distance != camera.distance:
            print(f"overhead: the client held the camera {found.distance:g} yd above its spot, not "
                  f"{camera.distance:g}", file=sys.stderr)
        return found
    print(f"overhead: camera distance not checked against the picture: {why}", file=sys.stderr)
    return camera


def saved_overhead_view(client: pathlib.Path, camera: str,
                        account_of=wowclient.camera_account) -> tuple[float, float, float] | None:
    try:
        account = account_of(camera)
    except ClientError:
        return None
    return wowclient.saved_view(client, account, OVERHEAD_VIEW)


def write_subs(folder: pathlib.Path, stem: str, trace: Trace, clip_from: int, clip_to: int) -> None:
    (folder / f"{stem}.ass").write_text(subtitles.ass(subtitles.cues(trace, clip_from, clip_to)), encoding="utf-8")
    (folder / f"{stem}.chapters.txt").write_text(
        subtitles.ffmetadata(subtitles.chapters(trace, clip_from), clip_to - clip_from), encoding="utf-8")


def write_marks(folder: pathlib.Path, stem: str, trace: Trace, clip_from: int, clip_to: int,
                camera: overhead.Camera | None, client: pathlib.Path) -> Marks:
    if camera is None:
        return []
    clip_from, clip_to = clip_from + MARK_LEAD_MS, clip_to + MARK_LEAD_MS
    found = overhead.samples(trace, camera, set(overhead.bots(trace)), clip_from, clip_to)
    drawn = overhead.marks(trace, found)
    files = specicons.files(drawn, client)
    (folder / f"{stem}.marks.txt").write_text(overhead.schedule(found, drawn, clip_from, clip_to), encoding="utf-8")
    return [(mark.filter_name, files[mark]) for mark in drawn]


def mux_command(ffmpeg: pathlib.Path, stem: str, seek: float, length: float, raw_name: str) -> list[str]:
    return [str(ffmpeg), "-hide_banner", "-loglevel", "error", "-y", "-ss", f"{seek:.3f}", "-i", raw_name,
            "-i", f"{stem}.ass", "-i", f"{stem}.chapters.txt", "-t", f"{length:.3f}",
            "-map", "0:v", "-map", "1:s", "-map_metadata", "2", "-map_chapters", "2",
            "-vf", f"freezedetect=n=-60dB:d={STILL_S},metadata=mode=print:file={stem}.still.txt", *CLIP_ENCODE,
            "-c:s", "copy", "-metadata:s:s:0", "title=Raid POV", "-disposition:s:0", "default", f"{stem}.mkv"]


def burn_graph(stem: str, marks: Marks) -> str:
    chain = [f"[0:v]sendcmd=f={stem}.marks.txt[v0]"]
    chain += [f"[v{number}][{number + FIRST_ICON}:v]{name}=x=-99:y=-99[v{number + 1}]"
              for number, (name, _) in enumerate(marks)]
    return ";".join(chain + [f"[v{len(marks)}]ass={stem}.ass[out]"])


def burn_command(ffmpeg: pathlib.Path, stem: str, source: str, out: str, seek: float = 0.0,
                 length: float = 0.0, marks: Marks | None = None) -> list[str]:
    cut = ["-ss", f"{seek:.3f}"] if seek else []
    span = ["-t", f"{length:.3f}"] if length else []
    icons = [part for _, icon in marks or [] for part in ("-i", str(icon))]
    picture = (["-filter_complex", burn_graph(stem, marks), "-map", "[out]"] if marks
               else ["-map", "0:v", "-vf", f"ass={stem}.ass"])
    return [str(ffmpeg), "-hide_banner", "-loglevel", "error", "-y", *cut, "-i", source,
            "-i", f"{stem}.chapters.txt", *icons, *span, *picture, "-map_metadata", "1", "-map_chapters", "1",
            *CLIP_ENCODE, "-movflags", "+faststart", out]


def still_spans(report: str, length: float) -> list[tuple[float, float]]:
    marks = re.findall(r"freeze_(start|end)=([\d.]+)", report)
    starts, ends = ([float(at) for kind, at in marks if kind == wanted] for wanted in ("start", "end"))
    return list(itertools.zip_longest(starts, ends, fillvalue=length))


def still_problems(clips: list[PullClip]) -> list[str]:
    return [f"pull {clip.number}: the picture stands still from {subtitles.video_clock(int(start * 1000))}"
            f" to {subtitles.video_clock(int(end * 1000))}" for clip in clips for start, end in clip.still]


def cut_pull(args, folder: pathlib.Path, raw: Raw, offset_ms: int, number: int, trace_path: pathlib.Path,
             outcome: str, progress: str, run=subprocess.run) -> PullClip:
    trace = Trace(trace_path)
    start_ms = trace_start_ms(trace)
    clip_from, clip_to = subtitles.clip_window(trace)
    seek, length, clip_from = clip_seek(raw, start_ms, offset_ms, clip_from, clip_to)
    if length <= 0:
        raise PovError(f"pull {number} lies outside the capture")
    stem = f"pull{number}"
    write_subs(folder, stem, trace, clip_from, clip_to)
    run(mux_command(args.ffmpeg, stem, seek, length, raw.path.name), cwd=folder, check=True, capture_output=True)
    report = folder / f"{stem}.still.txt"
    still = still_spans(report.read_text(encoding="utf-8"), length)
    report.unlink()
    return PullClip(number, trace_path, outcome, progress, clip_from, seek, length, still, start_ms)


def burn_pull(args, folder: pathlib.Path, raw: Raw, clip: PullClip, camera: overhead.Camera | None,
              run=subprocess.run) -> PullClip:
    trace = Trace(clip.trace)
    stem = f"pull{clip.number}"
    marks = write_marks(folder, stem, trace, clip.clip_from, subtitles.clip_window(trace)[1], camera, args.wow)
    run(burn_command(args.ffmpeg, stem, raw.path.name, f"{stem}.mp4", clip.seek, clip.length, marks), cwd=folder,
        check=True, capture_output=True)
    return clip


def per_pull(problems: list[str], number: int, work: Callable[[], object]):
    try:
        return work()
    except (PovError, specicons.IconError, subprocess.CalledProcessError, OSError, ValueError) as exc:
        detail = exc.stderr.strip() if isinstance(exc, subprocess.CalledProcessError) and exc.stderr else exc
        problems.append(f"pull {number}: {detail}")
        return None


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
        "start_ms": clip.start_ms,
        "seek": clip.seek,
    }


def index_markdown(info: dict) -> str:
    out = [f"# {info['title']}", "", f"Run {info['run']}, pool {info['pool']}, scenario {info['scenario']}, "
           f"recorded {info['date']}.", ""]
    for pull in info["pulls"]:
        result = pull["outcome"] + (f", {pull['progress']}" if pull["progress"] else "")
        out += [f"## Pull {pull['number']}: {result}", ""]
        camera = ", ".join(f"{at} {who}" for at, who in pull["camera"]) or "no camera note in the trace"
        out += [f"Video {pull.get('mp4') or pull['file']} ({pull['length']}). Camera: {camera}.", ""]
        if pull["deaths"]:
            out += ["| Video | Died | Role | Cause |", "|---|---|---|---|"]
            out += [f"| {at} | {name} | {role} | {cause} |" for at, name, role, cause in pull["deaths"]]
            out.append("")
    if info.get("problems"):
        out += ["## Problems", ""] + [f"- {problem}" for problem in info["problems"]] + [""]
    return "\n".join(out)


def record_view(args, call: Callable[[str], str], view: str, hwnd: int,
                saved: tuple[float, float, float] | None = None) -> int:
    stamp = datetime.datetime.now().strftime("%Y%m%d-%H%M")
    folder = new_folder(args.out, folder_name(args.boss, args.diff, stamp, view))
    print(f"{view}: recording into {folder}", file=sys.stderr)

    at, height = overhead_point(args.boss, args.at, args.height) if view == "overhead" else (None, None)
    run_id = dc.start_run(call, dc.start_command(args.scenario, args.pool, args.diff, args.pulls), time.monotonic,
                          time.sleep, unavailable=(soap.SoapUnavailable,))
    print(f"{view}: run {run_id} started", file=sys.stderr)

    title = f"{args.boss} {args.diff}, {view} view"
    live = args.out / LIVE_DIR / args.camera.lower()
    capture = Capture(args.ffmpeg, hwnd, folder / "raw.mkv", live)
    problems: list[str] = []
    try:
        command = watch_command(run_id, args.camera, view, at, height)
        reply = place_camera(call, args.camera, command, time.monotonic, time.sleep)
        print(f"{view}: {reply.strip().splitlines()[0]}", file=sys.stderr)
        capture.start()
        (live / LIVE_TITLE).write_text(title, encoding="utf-8")
        rest = watching_sleep(call, args.camera, command, time.sleep) if view == "overhead" else time.sleep
        runs = dc.wait_runs(call, [run_id], lambda: dc.read_log(DC_RUNS_FILE), time.monotonic, rest,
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
        clear_live(live)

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
            clip = per_pull(problems, row.number,
                            lambda: cut_pull(args, folder, raw, offset_ms, row.number, row.trace.path,
                                             row.trace.outcome, row.trace.progress_text))
            if clip:
                clips.append(clip)
        if camera and clips:
            camera = fit_camera(camera, folder, [(clip.number, clip.trace, clip.clip_from) for clip in clips])
        clips = [clip for clip in clips
                 if per_pull(problems, clip.number, lambda: burn_pull(args, folder, raw, clip, camera))]

    still = still_problems(clips)
    info = {
        "title": title,
        "boss": args.boss, "diff": args.diff, "view": view, "date": stamp, "run": run_id, "pool": args.pool,
        "scenario": args.scenario, "camera": args.camera, "pulls": [pull_entry(clip) for clip in clips],
        "problems": problems + still,
    }
    if camera:
        info["overhead"] = asdict(camera)
    (folder / "index.json").write_text(json.dumps(info, indent=1), encoding="utf-8")
    (folder / "index.md").write_text(index_markdown(info), encoding="utf-8")

    if clips and not problems:
        capture.raw.unlink()
        capture.raw.with_suffix(".json").unlink(missing_ok=True)
    print(f"{view}: {len(clips)} pull(s) cut" + (f", kept raw.mkv: {'; '.join(problems)}" if problems else ""),
          *still, sep="\n", file=sys.stderr)
    return 0 if clips and not problems else 3


def recording_locks(args) -> list[server.ServerLock]:
    owner = server.owner_text(f"raid pov recording: {args.boss} {','.join(args.views)} "
                              f"with {args.camera} on {args.pool}")
    return [server.ServerLock(args.locks / f"{RECORDING}{name}", owner) for name in (args.camera.lower(), args.pool)]


def record(args) -> int:
    args.camera = wowclient.character(args.camera)
    try:
        call = soap.Client()
    except soap.SoapError as exc:
        print(f"refused: {exc}", file=sys.stderr)
        return 2
    locks = recording_locks(args)
    try:
        for lock in locks:
            lock.acquire()
    except server.LockHeld as exc:
        for lock in locks:
            lock.release()
        print(f"refused: that camera or pool is already recording: {exc.owner}", file=sys.stderr)
        return 2
    try:
        # only after our locks: it switches the camera off, and window.sh waits on us once it has the server lock
        problems = preflight(args, call)
        if problems:
            for problem in problems:
                print(f"refused: {problem}", file=sys.stderr)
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
            clean_up(args.out)
    finally:
        keep_awake(False)
        for lock in locks:
            lock.release()


def clean_up(root: pathlib.Path, dry: bool = False) -> None:
    try:
        lines = retention.prune(root, datetime.datetime.now(), dry)
    except OSError as exc:
        lines = [f"cleaning up the recordings failed: {exc}"]
    print(*lines, sep="\n", end="\n" if lines else "", file=sys.stderr)


def prune(args) -> int:
    clean_up(args.out, args.dry_run)
    return 0


def keep(args) -> int:
    if not (args.folder / "index.json").is_file():
        raise PovError(f"no recording at {args.folder}")
    mark = args.folder / retention.KEEP
    if args.off:
        mark.unlink(missing_ok=True)
    else:
        mark.touch()
    return 0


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
    args.camera = wowclient.character(args.camera)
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
    wowclient.save_password(account, password)
    print(f"stored {account}'s password, readable only by this Windows user")

    held = server.ServerLock(args.locks / "server", "")
    if held.path.is_dir():
        print(f"skipped the trial login while the server lock is held: {held.read_owner() or 'no owner yet'}")
        return 0
    try:
        with server.ServerLock(args.locks / f"{RECORDING}{args.camera.lower()}",
                               server.owner_text(f"raid pov trial login of {args.camera}")):
            session = wowclient.bring_up(args.camera, args.wow, (WIDTH, HEIGHT), CORE)
            wowclient.close(session)
    except server.LockHeld as exc:
        print(f"skipped the trial login, the camera is in use: {exc.owner}")
        return 0
    print(f"trial login worked: {args.camera} logged in and out")
    return 0


def stored_camera(info: dict, args) -> overhead.Camera | None:
    if info.get("view") != "overhead" or not info["pulls"]:
        return None
    stored = info.get("overhead")
    if stored and "yaw" in stored:
        return overhead.Camera(**stored)
    camera = info.get("camera") or args.camera
    if not camera:
        print("no bot marks: this recording names no camera, pass --camera", file=sys.stderr)
        return None
    saved = saved_overhead_view(args.wow, camera)
    if saved is None:
        print(f"no bot marks: {camera} has no saved overhead view", file=sys.stderr)
        return None
    if stored:
        found = overhead.Camera(**stored, yaw=math.radians(saved[2]))
    else:
        at, height = overhead_point(info["boss"], None, None)
        found = overhead_camera(Trace(pathlib.Path(info["pulls"][0]["trace"])), at, height, saved)
    if found is None:
        return None
    found = fit_camera(found, args.folder, [(pull["number"], pathlib.Path(pull["trace"]), pull["clip_from"])
                                            for pull in info["pulls"]])
    info["overhead"] = asdict(found)
    return found


def date_pull(pull: dict, trace: Trace) -> None:
    if "start_ms" not in pull:
        pull["start_ms"] = trace_start_ms(trace)
        pull["clip_from"] -= pull["start_ms"] - int(trace.header["ts"])


def resub(args) -> int:
    info_path = args.folder / "index.json"
    info = json.loads(info_path.read_text(encoding="utf-8"))
    gone = [pull["file"] for pull in info["pulls"] if not (args.folder / pull["file"]).is_file()]
    if gone:
        raise PovError(f"{', '.join(gone)} is gone, and only an MKV can be redrawn")
    traces = [Trace(pathlib.Path(pull["trace"])) for pull in info["pulls"]]
    for pull, trace in zip(info["pulls"], traces):
        date_pull(pull, trace)
    camera = stored_camera(info, args)
    for pull, trace in zip(info["pulls"], traces):
        stem = f"pull{pull['number']}"
        _, clip_to = subtitles.clip_window(trace)
        write_subs(args.folder, stem, trace, pull["clip_from"], clip_to)
        marks = write_marks(args.folder, stem, trace, pull["clip_from"], clip_to, camera, args.wow)
        video = args.folder / pull["file"]
        temp = video.with_name(f"{stem}.resub.mkv")
        subprocess.run([str(args.ffmpeg), "-hide_banner", "-loglevel", "error", "-y", "-i", video.name,
                        "-i", f"{stem}.ass", "-i", f"{stem}.chapters.txt", "-map", "0:v", "-map", "1:s",
                        "-map_metadata", "2", "-map_chapters", "2", "-c", "copy", "-metadata:s:s:0",
                        "title=Raid POV", "-disposition:s:0", "default", temp.name],
                       cwd=args.folder, check=True)
        temp.replace(video)
        burnt = video.with_name(f"{stem}.resub.mp4")
        subprocess.run(burn_command(args.ffmpeg, stem, video.name, burnt.name, marks=marks), cwd=args.folder,
                       check=True)
        burnt.replace(video.with_suffix(".mp4"))
        fresh = pull_entry(PullClip(pull["number"], pathlib.Path(pull["trace"]), pull["outcome"], pull["progress"],
                                    pull["clip_from"], pull["seek"], 0.0))
        pull.update(camera=fresh["camera"], deaths=fresh["deaths"], mp4=fresh["mp4"])
    info_path.write_text(json.dumps(info, indent=1), encoding="utf-8")
    (args.folder / "index.md").write_text(index_markdown(info), encoding="utf-8")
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
                                                 "subtitles.")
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
    rec.add_argument("--pool", help=f"default <raid>{RECORDING_POOL}, os{RECORDING_POOL} for naxx")
    rec.add_argument("--pulls", type=int, default=1)
    rec.add_argument("--at", help="overhead centre: an anchor name or x,y,z[,o]")
    rec.add_argument("--height", type=float, help="overhead height above the centre, default 40")

    sub = commands.add_parser("subs", help="rewrite a recording's subtitles, chapters and MP4 from its traces")
    sub.add_argument("folder", type=pathlib.Path)
    sub.add_argument("--camera", help="the camera character, for an overhead recording whose index names none")
    sub.add_argument("--wow", type=pathlib.Path, default=WOW_CLIENT, help="the 3.3.5a client's folder")

    clean = commands.add_parser("prune", help="delete what the retention rules let go; record does it at its end")
    clean.add_argument("--dry-run", action="store_true", help="only list it")

    mark = commands.add_parser("keep", help="never delete anything of this recording")
    mark.add_argument("folder", type=pathlib.Path)
    mark.add_argument("--off", action="store_true", help="let the retention rules have it again")

    cam = commands.add_parser("camera-setup", help="store the camera account's password once, then try a login")
    cam.add_argument("--camera", required=True)

    for each in (rec, sub, clean, mark):
        each.add_argument("--out", type=pathlib.Path, default=OUT_ROOT)
    for each in (rec, sub):
        each.add_argument("--ffmpeg", type=pathlib.Path, default=FFMPEG)
    for each in (rec, cam):
        each.add_argument("--wow", type=pathlib.Path, default=WOW_CLIENT, help="the 3.3.5a client's folder")
        each.add_argument("--locks", type=pathlib.Path, default=LOCKS)

    args = parser.parse_args(argv)
    if args.command == "record":
        args.diff = args.diff or DEFAULT_DIFF[args.raid]
        if refusal := diff_refusal(args.raid, args.diff):
            parser.error(refusal)
        args.pool = args.pool or pool_name(args.raid, RECORDING_POOL)
        if not dc.valid_pool(args.pool):
            parser.error(f"bad pool name {args.pool}")
    if args.command in ("subs", "keep"):
        args.folder = args.folder if args.folder.is_absolute() else args.out / args.folder
    return args


def main(argv: list[str]) -> int:
    args = parse_args(argv)
    commands = {"record": record, "subs": resub, "prune": prune, "keep": keep, "camera-setup": camera_setup}
    try:
        return commands[args.command](args)
    except (PovError, ClientError, specicons.IconError) as exc:
        print(f"refused: {exc}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
