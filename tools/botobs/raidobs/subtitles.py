from __future__ import annotations

import bisect
from dataclasses import dataclass

from .records import REFUSALS
from .trace import Trace, combat_deaths, notes, own_blow, own_blow_spell

HP_COLUMN = 5

BOT_HOLD_MIN_MS = 1500
BOT_HOLD_MAX_MS = 4000
BOT_LINES = 3
RAID_HOLD_MIN_MS = 3000
RAID_HOLD_MAX_MS = 6000
RAID_LINES = 4
REPEAT_MS = 5000

QUIET_MOVES = {"dup", "wait", "there"}

PRE_ROLL_MS = 10000
POST_ROLL_MS = 5000

ASS_HEADER = """[Script Info]
ScriptType: v4.00+
PlayResX: 2560
PlayResY: 1440
WrapStyle: 0
ScaledBorderAndShadow: yes

[V4+ Styles]
Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, \
Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, \
MarginL, MarginR, MarginV, Encoding
Style: Raid,Arial,36,&H00FFFFFF,&H000000FF,&H00000000,&H80000000,0,0,0,0,100,100,0,0,1,2,1,7,40,40,30,1
Style: Bot,Arial,36,&H0080FFFF,&H000000FF,&H00000000,&H80000000,0,0,0,0,100,100,0,0,1,2,1,1,40,40,40,1
Style: Marks,Arial,24,&H00FFFFFF,&H000000FF,&H00000000,&H00000000,-1,0,0,0,100,100,0,0,1,2,0,4,0,0,0,1

[Events]
Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text
"""


@dataclass(frozen=True)
class Line:
    t: int
    text: str


@dataclass(frozen=True)
class Cue:
    start: int
    end: int
    style: str
    text: str
    layer: int = 0


@dataclass(frozen=True)
class Chapter:
    start: int
    title: str


@dataclass(frozen=True)
class Death:
    at: int
    name: str
    role: str
    cause: str


def clip_window(trace: Trace) -> tuple[int, int]:
    ends = trace.of("end")
    last = ends[0]["t"] if ends else (trace.records[-1]["t"] if trace.records else 0)
    return -PRE_ROLL_MS, last + POST_ROLL_MS


def video_clock(ms: int) -> str:
    seconds = max(0, int(ms)) // 1000
    hours, rest = divmod(seconds, 3600)
    if hours:
        return f"{hours}:{rest // 60:02d}:{rest % 60:02d}"
    return f"{rest // 60}:{rest % 60:02d}"


def spell_name(trace: Trace, spell_id) -> str:
    if not spell_id:
        return "melee"
    return trace.spells.get(spell_id) or f"spell {spell_id}"


def camera_spans(trace: Trace) -> list[tuple[int, int | None]]:
    spans: list[tuple[int, int | None]] = []
    for rec in notes(trace, "raid.pov"):
        mode, _, arg = str(rec.get("txt", "")).partition(" ")
        guid = int(arg) if mode == "follow" and arg.isdigit() else None
        if not spans or spans[-1][1] != guid:
            spans.append((rec["t"], guid))
    return spans


def death_cause(trace: Trace, death: dict) -> str:
    if death.get("cause") in ("self", "script"):
        return "script"
    if own_blow(death):
        spell = own_blow_spell(death)
        return spell_name(trace, spell) if spell else "fall or environment"

    killer = death.get("killer")
    blow = death.get("blow") or []
    rewind = sorted((row for row in death.get("rewind") or [] if len(row) >= 4), key=lambda row: row[0])
    for row in reversed(rewind):
        if blow and row[1] == blow[0] and (len(blow) < 2 or row[3] == blow[1]):
            return blow_text(trace, row[2], killer)
    for row in reversed(rewind):
        if row[1] == killer:
            return blow_text(trace, row[2], killer)
    return f"killed by {trace.name(killer)}"


def blow_text(trace: Trace, spell_id, killer) -> str:
    if spell_id:
        return spell_name(trace, spell_id)
    return f"melee from {trace.name(killer)}"


def deaths(trace: Trace, clip_from: int) -> list[Death]:
    return [
        Death(d["t"] - clip_from, trace.name(d["g"]), trace.role(d["g"]), death_cause(trace, d))
        for d in combat_deaths(trace)
        if d.get("g") not in trace.humans
    ]


def phase_lines(trace: Trace) -> list[Line]:
    held: dict[str, str] = {}
    out = []
    for rec in trace.of("note"):
        key = str(rec.get("k", ""))
        if not key.endswith(".phase"):
            continue
        value = str(rec.get("txt", ""))
        # every bot writes its own copy of the phase note
        if held.get(key) == value:
            continue
        held[key] = value
        out.append(Line(rec["t"], f"phase {value}"))
    return out


def raid_lines(trace: Trace, spans: list[tuple[int, int | None]]) -> list[Line]:
    out = []
    for rec in trace.of("cast"):
        if rec.get("s") in trace.bosses and rec.get("ct"):
            target = rec.get("tgt")
            on = f" on {trace.name(target)}" if target and target in trace.roles else ""
            out.append(Line(rec["t"], f"{trace.name(rec['s'])} casts {spell_name(trace, rec.get('sp'))}{on}"
                                      f" ({rec['ct'] / 1000:.1f}s)"))
    for death in combat_deaths(trace):
        if death.get("g") not in trace.humans:
            out.append(Line(death["t"], f"{trace.name(death['g'])} died: {death_cause(trace, death)}"))
    for t, guid in spans[1:]:
        out.append(Line(t, f"camera on {trace.name(guid)}" if guid else "camera overhead"))
    out.sort(key=lambda line: line.t)
    return out


def bot_lines(trace: Trace, guid: int, t_from: int, t_to: int) -> list[Line]:
    out = []
    shown: dict[tuple, int] = {}
    last_move = ("", -REPEAT_MS)
    for rec in trace.records:
        t = rec.get("t", 0)
        if t < t_from:
            continue
        if t >= t_to:
            break

        event = rec.get("e")
        if event == "cast" and rec.get("s") == guid and not rec.get("tr"):
            target = rec.get("tgt", 0)
            shown[(rec.get("sp"), target)] = t
            on = f" on {trace.name(target)}" if target and target != guid else ""
            out.append(Line(t, f"casts {spell_name(trace, rec.get('sp'))}{on}"))
        elif event in ("dmg", "heal") and rec.get("s") == guid and rec.get("sp"):
            key = (rec["sp"], rec.get("d", 0))
            last = shown.get(key)
            shown[key] = t
            if last is not None and t - last < REPEAT_MS:
                continue
            target = rec.get("d", 0)
            on = "self" if target == guid else trace.name(target)
            out.append(Line(t, f"{spell_name(trace, rec['sp'])} on {on}"))
        elif event == "move" and rec.get("g") == guid:
            reason = rec.get("r", "")
            if reason in QUIET_MOVES:
                continue
            text = f"move: {rec.get('by', '?')}"
            if reason in REFUSALS:
                text += f" REFUSED ({reason})"
            elif reason:
                text += f" ({reason})"
            if text == last_move[0] and t - last_move[1] < REPEAT_MS:
                continue
            last_move = (text, t)
            out.append(Line(t, text))
    return out


def hp_series(trace: Trace, guids: set) -> dict[int, list[tuple[int, int]]]:
    out: dict[int, list[tuple[int, int]]] = {}
    for snap in trace.of("snap"):
        for row in snap.get("u", []):
            if len(row) > HP_COLUMN and row[0] in guids:
                series = out.setdefault(row[0], [])
                if not series or series[-1][1] != row[HP_COLUMN]:
                    series.append((snap["t"], row[HP_COLUMN]))
    return out


def value_at(series: list[tuple[int, int]], t: int):
    index = bisect.bisect_right(series, (t, float("inf"))) - 1
    return series[index][1] if index >= 0 else None


def shown_bosses(trace: Trace, series: dict[int, list[tuple[int, int]]]) -> list[int]:
    hurt = [guid for guid, points in series.items() if any(hp < 100 for _, hp in points)]
    return sorted(hurt or series, key=trace.name)


def held(lines: list[Line], hold_min: int, hold_max: int, keep: int) -> list[tuple[int, int, str]]:
    out = []
    for index, line in enumerate(lines):
        end = line.t + hold_max
        if index + keep < len(lines):
            end = min(end, max(line.t + hold_min, lines[index + keep].t))
        out.append((line.t, end, line.text))
    return out


def block(style: str, header, events: list[tuple[int, int, str]], header_times: list[int],
          keep: int, t_from: int, t_to: int, header_last: bool) -> list[Cue]:
    points = {t_from, t_to}
    points.update(t for t in header_times if t_from < t < t_to)
    for start, end, _ in events:
        points.update(t for t in (start, end) if t_from < t < t_to)
    points = sorted(points)

    cues: list[Cue] = []
    for a, b in zip(points, points[1:]):
        active = [text for start, end, text in events if start <= a < end][-keep:]
        head = header(a)
        lines = active + [head] if header_last else [head] + active
        text = "\\N".join(escape(line) for line in lines if line)
        if not text:
            continue
        if cues and cues[-1].text == text and cues[-1].end == a - t_from:
            cues[-1] = Cue(cues[-1].start, b - t_from, style, text)
        else:
            cues.append(Cue(a - t_from, b - t_from, style, text))
    return cues


def escape(text: str) -> str:
    return text.replace("\\", "/").replace("{", "(").replace("}", ")").replace("\n", " ")


def cues(trace: Trace, clip_from: int, clip_to: int) -> list[Cue]:
    spans = camera_spans(trace)

    bosses = hp_series(trace, set(trace.bosses))
    boss_guids = shown_bosses(trace, bosses)
    phases = phase_lines(trace)
    phase_times = [line.t for line in phases]

    def raid_header(t: int) -> str:
        parts = []
        for guid in boss_guids:
            hp = value_at(bosses[guid], t)
            if hp is not None:
                parts.append(f"{trace.name(guid)} {round(hp, 1):g}%")
        index = bisect.bisect_right(phase_times, t) - 1
        if index >= 0:
            parts.append(phases[index].text)
        return "  |  ".join(parts)

    raid_events = held(raid_lines(trace, spans), RAID_HOLD_MIN_MS, RAID_HOLD_MAX_MS, RAID_LINES)
    boss_times = [t for guid in boss_guids for t, _ in bosses[guid]]
    out = block("Raid", raid_header, raid_events, boss_times + phase_times, RAID_LINES,
                clip_from, clip_to, header_last=False)

    if not spans:
        return out

    followed = {guid for _, guid in spans if guid}
    health = hp_series(trace, followed)
    span_times = [t for t, _ in spans]

    def followed_at(t: int) -> int | None:
        index = bisect.bisect_right(span_times, t) - 1
        return spans[max(index, 0)][1]

    def bot_header(t: int) -> str:
        guid = followed_at(t)
        if not guid:
            return ""
        label = f"{trace.name(guid)} ({trace.role(guid)})"
        hp = value_at(health.get(guid, []), t)
        if hp is None:
            return label
        return f"{label}  {'dead' if hp == 0 else f'{round(hp)}%'}"

    lines: list[Line] = []
    for index, (start, guid) in enumerate(spans):
        if not guid:
            continue
        begin = clip_from if index == 0 else start
        end = spans[index + 1][0] if index + 1 < len(spans) else clip_to
        lines.extend(bot_lines(trace, guid, begin, end))
    bot_events = held(lines, BOT_HOLD_MIN_MS, BOT_HOLD_MAX_MS, BOT_LINES)
    header_times = span_times + [t for points in health.values() for t, _ in points]
    out += block("Bot", bot_header, bot_events, header_times, BOT_LINES, clip_from, clip_to, header_last=True)
    return out


def ass_time(ms: int) -> str:
    centis = max(0, int(ms)) // 10
    hours, rest = divmod(centis, 360000)
    minutes, rest = divmod(rest, 6000)
    return f"{hours}:{minutes:02d}:{rest // 100:02d}.{rest % 100:02d}"


def ass(cue_list: list[Cue]) -> str:
    body = "".join(
        f"Dialogue: {c.layer},{ass_time(c.start)},{ass_time(c.end)},{c.style},,0,0,0,,{c.text}\n" for c in cue_list
    )
    return ASS_HEADER + body


def chapters(trace: Trace, clip_from: int) -> list[Chapter]:
    out = [Chapter(0, "Pre-pull"), Chapter(-clip_from, f"{video_clock(-clip_from)} Pull")]
    for line in phase_lines(trace)[1:]:
        out.append(Chapter(line.t - clip_from, f"{video_clock(line.t - clip_from)} {line.text}"))
    for death in deaths(trace, clip_from):
        out.append(Chapter(death.at, f"{video_clock(death.at)} {death.name} died: {death.cause}"))
    out.sort(key=lambda chapter: chapter.start)
    return [c for c in out if c.start >= 0]


def ffmetadata(chapter_list: list[Chapter], length_ms: int) -> str:
    out = [";FFMETADATA1"]
    for index, chapter in enumerate(chapter_list):
        end = chapter_list[index + 1].start if index + 1 < len(chapter_list) else length_ms
        out += ["[CHAPTER]", "TIMEBASE=1/1000", f"START={chapter.start}", f"END={max(end, chapter.start)}",
                f"title={meta_escape(chapter.title)}"]
    return "\n".join(out) + "\n"


def meta_escape(text: str) -> str:
    for char in ("\\", "=", ";", "#", "\n"):
        text = text.replace(char, "\\" + char)
    return text
