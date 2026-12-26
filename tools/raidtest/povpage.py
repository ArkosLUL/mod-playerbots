from __future__ import annotations

import datetime
import html
import math
import re
import urllib.parse
from dataclasses import dataclass

NAME = "Raid POV"
LEAD_S = 5
CHART_BINS = 90
CHART_HEIGHT = 40
ROLE_WORDS = {"heal": "healer"}
ROLE_CLASSES = {"tank": "tank", "heal": "heal"}
STACK_ORDER = ("tank", "heal", "dps")
SMALL_WORDS = ("of", "the")
RAIDS = {"icc": "Icecrown Citadel", "rs": "Ruby Sanctum", "totc": "Trial of the Crusader", "uld": "Ulduar",
         "eoe": "Eye of Eternity", "os": "Obsidian Sanctum", "naxx": "Naxxramas"}
OTHER_RAID = "Other raids"

STYLE = """
:root{color-scheme:dark;--bg:#121417;--panel:#1b1e23;--press:#262a31;--line:#2b2f37;--ink:#eef0f2;--dim:#a3aab4;
--tank:#338ced;--heal:#19b53a;--dps:#737a83;--kill:#e5c06a;--live:#ff5a52;--warn:#f0a35e;--pad:24px}
*{box-sizing:border-box;margin:0;padding:0}
html{-webkit-text-size-adjust:100%}
body{background:var(--bg);color:var(--ink);font:16px/1.4 -apple-system,system-ui,"Segoe UI",sans-serif;
font-variant-numeric:tabular-nums;touch-action:manipulation;-webkit-tap-highlight-color:transparent}
main{max-width:1040px;margin:0 auto;padding:12px var(--pad) 56px}
a{color:inherit;text-decoration:none}
ul,ol{list-style:none}
svg{display:block}
:focus-visible{outline:2px solid var(--ink);outline-offset:2px}
h1{font-size:30px;line-height:1.2;font-weight:700;letter-spacing:-.015em}
h2{font-size:16px;font-weight:600}
.dim{color:var(--dim)}
.kill{color:var(--kill)}
.inline{text-decoration:underline;text-underline-offset:3px}
.top{display:flex;justify-content:space-between;align-items:center;gap:8px;min-height:44px}
.back{display:inline-flex;align-items:center;gap:6px;min-height:44px;padding-right:12px;color:var(--dim)}
.back svg{width:10px;height:16px;fill:none;stroke:currentColor;stroke-width:2}
.button{display:inline-flex;align-items:center;justify-content:center;min-height:44px;padding:0 16px;
border:1px solid var(--line);border-radius:10px;color:var(--ink);font-weight:500;white-space:nowrap}
.button.main{background:var(--ink);border-color:var(--ink);color:var(--bg);font-weight:600}
.go{display:grid;place-items:center;width:48px;height:48px;border-radius:50%;background:var(--ink);color:var(--bg)}
.go svg{width:22px;height:22px;margin-left:2px;fill:currentColor}
.problem{border-left:3px solid var(--warn);padding:2px 0 2px 12px;margin-top:10px;overflow-wrap:anywhere}
.empty{padding:32px 0;color:var(--dim)}
.recording .empty{padding:12px 0}
@media (hover:hover){.button:hover,.bosses a:hover,.stream:hover,.deaths a:hover{background:var(--panel)}
.button.main:hover,a:hover>.go{background:#fff}}
.button:active,.bosses a:active,.stream:active,.deaths a:active{background:var(--press)}
.button.main:active,a:active>.go{background:var(--dim)}

.streams{display:grid;grid-template-columns:repeat(auto-fit,minmax(300px,1fr));gap:12px;margin:16px 0 8px}
.stream{display:grid;grid-template-columns:48px 1fr;gap:2px 16px;align-items:center;padding:16px;border-radius:14px;
background:var(--panel)}
.stream .go{grid-row:span 2}
.stream b{font-size:20px;font-weight:600;line-height:1.25;align-self:end}
.stream .dim{align-self:start}
.on{color:var(--live);font-weight:600}
.on::before{content:"";display:inline-block;width:8px;height:8px;margin-right:6px;border-radius:50%;
background:currentColor;vertical-align:1px}
.raid{margin-top:32px}
.streams+.raid,.top+.raid{margin-top:16px}
.raid h2{font-size:22px;font-weight:700}
.bosses{margin-top:8px}
.bosses li{border-top:1px solid var(--line)}
.bosses a{display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1.2fr) 9px;gap:0 20px;align-items:center;
min-height:76px;padding:12px 8px;margin:0 -8px;border-radius:8px}
.bosses span span{display:block}
.bosses b{display:block;font-size:19px;font-weight:600;line-height:1.3}
.bosses .last{font-weight:500;line-height:1.55}
.bosses svg{width:9px;height:15px;fill:none;stroke:var(--dim);stroke-width:2}

.head{display:flex;flex-wrap:wrap;justify-content:space-between;align-items:baseline;gap:6px 24px;margin-bottom:12px}
.legend{display:flex;flex-wrap:wrap;gap:4px 16px;color:var(--dim);font-size:14px}
.key::before{content:"";display:inline-block;width:9px;height:9px;margin-right:6px;border-radius:2px;
background:var(--dps)}
.key.tank::before{background:var(--tank)}.key.heal::before{background:var(--heal)}
.recording{padding:16px 0 6px;border-top:1px solid var(--line)}
.recording header{display:flex;flex-wrap:wrap;justify-content:space-between;gap:0 16px}
.pull{display:grid;grid-template-columns:minmax(0,1fr) 62px;gap:0 16px;align-items:center;padding-top:10px}
.pull>.button{padding:0}
.watch{display:grid;grid-template-columns:48px 168px minmax(0,1fr);gap:4px 16px;align-items:center;min-height:52px}
.result{font-size:19px;font-weight:600;line-height:1.25}
.each{grid-column:2/-1;font-size:14px;color:var(--dim)}
.chart{display:block;width:100%;height:40px}
.chart .base{fill:var(--line)}.chart .minute{fill:var(--line)}
.chart .tank{fill:var(--tank)}.chart .heal{fill:var(--heal)}.chart .dps{fill:var(--dps)}
details{grid-column:1/-1}
summary{display:flex;align-items:center;gap:8px;min-height:44px;padding-left:64px;color:var(--dim);cursor:pointer;
list-style:none}
summary::-webkit-details-marker{display:none}
summary svg{width:8px;height:14px;fill:none;stroke:currentColor;stroke-width:2}
details[open] summary svg{transform:rotate(90deg)}
details .deaths{margin:0 0 12px 56px}
details .deaths li{border-top:1px solid var(--line)}
.none{grid-column:1/-1;padding:10px 0 12px 64px;color:var(--dim)}

.deaths li>*{display:grid;grid-template-columns:60px minmax(0,1fr) auto;gap:0 8px;align-content:center;min-height:48px;
padding:7px 8px;border-radius:8px}
.deaths li+li{border-top:1px solid var(--line)}
.deaths time{font-weight:600}
.deaths .cause{font-weight:500;overflow-wrap:anywhere}
.deaths .times{color:var(--dim)}
.deaths .who{grid-column:2/-1;display:grid;grid-template-columns:repeat(auto-fill,minmax(128px,1fr));gap:0 8px;
font-size:14px;color:var(--dim)}
.deaths .who b{font-weight:500;color:var(--ink)}
.deaths [aria-current]{background:var(--press)}

.player{max-width:1760px}
.player .top{padding-bottom:8px;min-height:52px}
.left{display:contents}
.stage{position:relative;margin:0 calc(-1*var(--pad));background:var(--bg);z-index:1}
video{display:block;width:100%;aspect-ratio:16/9;max-height:calc(100vh - 120px);background:#000}
.seek{position:relative;margin:0 var(--pad);padding:6px 0 8px;cursor:pointer}
.seek .now{position:absolute;top:2px;bottom:2px;left:0;width:2px;background:var(--ink);pointer-events:none}
.about{padding:14px 0 18px}
.about .line{display:flex;flex-wrap:wrap;justify-content:space-between;align-items:center;gap:10px 16px}
.pulls{display:flex;flex-wrap:wrap;gap:8px;margin-top:14px}
.pulls [aria-current]{background:var(--press);border-color:var(--press)}
.fine{margin-top:10px;font-size:14px;color:var(--dim);overflow-wrap:anywhere}
.failed{margin-top:12px;padding:14px 16px;border-radius:10px;background:var(--panel)}
.failed code{display:block;margin-top:6px;font:15px ui-monospace,Consolas,monospace;overflow-wrap:anywhere;
user-select:all;-webkit-user-select:all}
.fallen h2{display:flex;justify-content:space-between;gap:16px;padding:12px 0 8px;border-top:1px solid var(--line)}
.fallen h2 span{font-weight:400;color:var(--dim)}
.fallen .deaths{margin:0 -8px}
[hidden]{display:none!important}
@media (min-height:600px) and (max-width:999px){.stage{position:sticky;top:0}}
@media (min-width:1000px){
.split{display:grid;grid-template-columns:minmax(0,1fr) 340px;gap:0 28px;align-items:start}
.left{display:block;position:sticky;top:12px}
.alone{grid-template-columns:minmax(0,1fr)}
.stage,.seek{margin:0}
.stage,.stage+.about{max-width:calc((100vh - 230px)*16/9)}
video{border-radius:10px;max-height:none}
.fallen h2{border-top:0;padding-top:0}
.watch{grid-template-columns:48px 176px minmax(0,1fr)}
details .deaths{columns:2;column-gap:24px}
.deaths li{break-inside:avoid}}
@media (min-width:1400px){.split:not(.alone){grid-template-columns:minmax(0,1fr) 400px}}
@media (max-width:599px){:root{--pad:16px}
h1{font-size:26px}
.bosses a{grid-template-columns:minmax(0,1fr) 9px;gap:2px 12px}
.bosses a>span{grid-column:1}
.bosses a>span:first-child{display:flex;justify-content:space-between;align-items:baseline;gap:12px}
.bosses svg{grid-row:1/3;grid-column:2}
.watch{grid-template-columns:48px minmax(0,1fr)}
.watch .chart{grid-column:1/-1}
.pull>.button{align-self:start;margin-top:4px}
summary,.none{padding-left:0}
details .deaths{margin-left:-8px}}
"""

PLAY = '<svg viewBox="0 0 24 24" aria-hidden="true"><path d="M7 4.5v15l12.5-7.5z"/></svg>'
BACK = '<svg viewBox="0 0 10 16" aria-hidden="true"><path d="M8.5 1.5 2 8l6.5 6.5"/></svg>'
NEXT = '<svg viewBox="0 0 9 15" aria-hidden="true"><path d="M1.5 1.5 7.5 7.5l-6 6"/></svg>'
ICON = ("data:image/svg+xml," + urllib.parse.quote(
    '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24"><circle cx="12" cy="12" r="12" fill="#eef0f2"/>'
    '<path d="M9.5 7v10l8-5z" fill="#121417"/></svg>'))

FRONT_SCRIPT = """
async function refresh() {
  if (document.hidden) return;
  try {
    const reply = await fetch(location.href);
    if (!reply.ok) return;
    const fresh = new DOMParser().parseFromString(await reply.text(), "text/html").querySelector("main");
    const main = document.querySelector("main");
    if (fresh.innerHTML !== main.innerHTML) main.innerHTML = fresh.innerHTML;
  } catch {}
}
setInterval(refresh, 15000);
document.addEventListener("visibilitychange", refresh);
addEventListener("pageshow", event => event.persisted && refresh());
"""

WATCH_SCRIPT = """
const video = document.querySelector("video");
const chart = document.querySelector(".seek");
const now = document.querySelector(".now");
const deaths = [...document.querySelectorAll(".deaths a")];
const LEAD = %d;
let aimed = null;
function seek(at) {
  const go = () => { video.currentTime = Math.max(0, at); };
  if (video.readyState) go(); else video.addEventListener("loadedmetadata", go, {once: true});
  video.play().catch(() => {});
  const box = video.getBoundingClientRect();
  if (box.top < 0 || box.bottom > innerHeight) video.scrollIntoView({block: "nearest"});
}
function mark() {
  if (!video.readyState) return;
  const at = video.currentTime;
  if (aimed && (at >= aimed.dataset.t || at < aimed.dataset.t - LEAD - 1)) aimed = null;
  const current = aimed || deaths.filter(death => death.dataset.t <= at).pop();
  for (const death of deaths)
    if (death === current) death.setAttribute("aria-current", "true"); else death.removeAttribute("aria-current");
  if (now) now.style.left = Math.min(100, 100 * at / chart.dataset.span) + "%%";
}
for (const death of deaths) death.addEventListener("click", event => {
  if (event.metaKey || event.ctrlKey) return;
  event.preventDefault();
  aimed = death;
  seek(death.dataset.t - LEAD);
});
if (chart) chart.addEventListener("click", event => {
  const box = chart.getBoundingClientRect();
  aimed = null;
  seek(chart.dataset.span * (event.clientX - box.left) / box.width);
});
for (const name of ["timeupdate", "seeking", "loadedmetadata"]) video.addEventListener(name, mark);
const fail = () => { document.querySelector(".failed").hidden = false; };
video.addEventListener("error", fail);
if (video.error) fail();
""" % LEAD_S

LIVE_SCRIPT = """
const video = document.querySelector("video");
const show = name => { document.querySelector(name).hidden = false; };
if (!video.canPlayType("application/vnd.apple.mpegurl")) {
  document.querySelector(".stage").hidden = true;
  show(".unsupported");
}
const timer = setInterval(check, 10000);
async function check() {
  try {
    const reply = await fetch(video.getAttribute("src"), {method: "HEAD", cache: "no-store"});
    if (reply.status !== 404) return;
    clearInterval(timer);
    show(".ended");
    document.querySelector(".on").hidden = true;
  } catch {}
}
video.addEventListener("error", check);
video.addEventListener("ended", check);
"""


def text(value: object) -> str:
    return "" if value is None else str(value).strip()


def items(value: object) -> list:
    return value if isinstance(value, list) else []


def esc(value: object) -> str:
    return html.escape(text(value))


def capital(words: str) -> str:
    return words[:1].upper() + words[1:]


def listed(*parts: str) -> str:
    return esc(", ".join(part for part in parts if part))


def plural(count: int, word: str) -> str:
    return f"{count} {word}{'' if count == 1 else 's'}"


def seconds(clock: object) -> int | None:
    if not re.fullmatch(r"\d+(:[0-5]?\d){1,2}", text(clock)):
        return None
    total = 0
    for part in text(clock).split(":"):
        total = total * 60 + int(part)
    return total


@dataclass
class Death:
    at: str
    name: str
    role: str
    cause: str

    @property
    def stack(self) -> str:
        return ROLE_CLASSES.get(self.role, "dps")


@dataclass
class Pull:
    number: str
    outcome: str
    progress: str
    length: str
    mp4: str
    file: str
    deaths: list[Death]
    camera: list[tuple[str, str]]

    @classmethod
    def read(cls, position: int, entry: dict) -> Pull:
        deaths = [Death(*(text(part) for part in (*row, "", "", "", "")[:4])) for row in items(entry.get("deaths"))
                  if isinstance(row, list)]
        camera = [(text(row[0]), text(row[1])) for row in items(entry.get("camera"))
                  if isinstance(row, list) and len(row) > 1]
        return cls(text(entry.get("number")) or str(position), text(entry.get("outcome")), text(entry.get("progress")),
                   text(entry.get("length")), text(entry.get("mp4")), text(entry.get("file")), deaths, camera)

    @property
    def killed(self) -> bool:
        return self.outcome.lower() == "kill"

    @property
    def result(self) -> tuple[str, str]:
        outcome = capital(self.outcome) or "Unknown result"
        found = re.fullmatch(r"([\d.]+%)(?:\s*\((.*)\))?", self.progress)
        if found and self.killed:
            return outcome, ""
        if found:
            return f"{outcome} at {found.group(1)}", found.group(2) or ""
        return outcome + (f", {self.progress}" if self.progress else ""), ""

    @property
    def span(self) -> int:
        return seconds(self.length) or max((seconds(death.at) or 0 for death in self.deaths), default=0)


@dataclass
class Recording:
    folder: str
    boss: str
    diff: str
    view: str
    title: str
    date: str
    run: str
    problems: list[str]
    pulls: list[Pull]
    raid: str

    @classmethod
    def read(cls, folder: str, info: dict) -> Recording:
        return cls(folder, text(info.get("boss")), text(info.get("diff")), text(info.get("view")),
                   text(info.get("title")), text(info.get("date")), text(info.get("run")),
                   [text(problem) for problem in items(info.get("problems"))],
                   [Pull.read(place, entry) for place, entry in enumerate(items(info.get("pulls")), 1)
                    if isinstance(entry, dict)],
                   RAIDS.get(text(info.get("scenario")).partition("-")[0], OTHER_RAID))

    @property
    def heading(self) -> str:
        parts = [self.diff.upper(), view_name(self.view)]
        return " ".join(part for part in parts if part) or self.title or self.folder


@dataclass
class Stream:
    camera: str
    title: str
    path: str

    @property
    def parts(self) -> tuple[str, str, str]:
        found = re.fullmatch(r"([\w-]+) (\w+), (.+) view", self.title)
        if not found:
            return self.title or self.camera, "", ""
        slug, diff, view = found.groups()
        return boss_name(slug), f"{diff.upper()} {view_name(view)}", slug


def vlc_link(url: str) -> str:
    return "vlc-x-callback://x-callback-url/stream?url=" + urllib.parse.quote(url, safe="")


def file_path(recording: Recording, name: str) -> str:
    return f"/{urllib.parse.quote(recording.folder, safe='')}/{urllib.parse.quote(name, safe='')}"


def link(**query: object) -> str:
    return html.escape("/?" + urllib.parse.urlencode(query))


def boss_name(slug: str) -> str:
    words = [word if place and word in SMALL_WORDS else word.capitalize()
             for place, word in enumerate(slug.split("-"))]
    return " ".join(words) or "Other"


def view_name(view: str) -> str:
    kind, _, who = view.partition(":")
    if kind == "bot" and who:
        return f"{who}\N{RIGHT SINGLE QUOTATION MARK}s view"
    return f"{ROLE_WORDS.get(view, view)} view" if view else ""


def when(stamp: str, today: datetime.date | None = None) -> str:
    try:
        moment = datetime.datetime.strptime(stamp, "%Y%m%d-%H%M")
    except ValueError:
        return stamp
    today = today or datetime.date.today()
    days = (today - moment.date()).days
    if days in (0, 1):
        return f"{'yesterday' if days else 'today'} {moment:%H:%M}"
    return f"{moment:%a %d %b %H:%M}" if moment.year == today.year else f"{moment:%d %b %Y %H:%M}"


def document(title: str, body: str, script: str = "", kind: str = "") -> str:
    return ('<!doctype html><html lang="en"><head><meta charset="utf-8">'
            '<meta name="viewport" content="width=device-width,initial-scale=1">'
            '<meta name="color-scheme" content="dark"><meta name="theme-color" content="#121417">'
            f'<link rel="icon" href="{ICON}"><title>{esc(title)}</title><style>{STYLE}</style></head>'
            f'<body><main class="{kind}">{body}</main>{f"<script>{script}</script>" if script else ""}</body></html>')


def back(href: str, label: str) -> str:
    return f'<a class="back" href="{href}">{BACK}{esc(label)}</a>'


def result_line(pull: Pull) -> str:
    return f'<span class="result{" kill" if pull.killed else ""}">{esc(pull.result[0])}</span>'


def problem_lines(recording: Recording) -> str:
    return "".join(f'<p class="problem">Problem: {esc(problem)}</p>' for problem in recording.problems)


def line_every(span: int) -> int:
    return 1 if span <= 1200 else 5


def chart_stacks(pull: Pull, span: int) -> dict[int, list[Death]]:
    width = max(1, math.ceil(span / CHART_BINS))
    stacks: dict[int, list[Death]] = {}
    for death in pull.deaths:
        at = seconds(death.at)
        if at is not None and at <= span:
            stacks.setdefault(at // width * width, []).append(death)
    return stacks


def tallest_stack(pulls: list[Pull], span: int) -> int:
    return max((len(stack) for pull in pulls for stack in chart_stacks(pull, span).values()), default=0)


def death_chart(pull: Pull, span: int, tallest: int) -> str:
    if not span:
        return ""
    width = max(1, math.ceil(span / CHART_BINS))
    step = min(6.0, (CHART_HEIGHT - 2) / max(1, tallest))
    out = [f'<svg class="chart" viewBox="0 0 {span} {CHART_HEIGHT}" preserveAspectRatio="none" aria-hidden="true">']
    line = span / 700
    out += [f'<rect class="minute" x="{minute}" y="0" width="{line:.2f}" height="{CHART_HEIGHT}"/>'
            for minute in range(60 * line_every(span), pull.span, 60 * line_every(span))]
    out.append(f'<rect class="base" x="0" y="{CHART_HEIGHT - 2}" width="{pull.span}" height="2"/>')
    for start, stack in sorted(chart_stacks(pull, span).items()):
        ordered = sorted(stack, key=lambda death: STACK_ORDER.index(death.stack))
        out.append(f"<g><title>{esc(stack[0].at)}, {len(stack)} died</title>")
        out += [f'<rect class="{death.stack}" x="{start}" y="{CHART_HEIGHT - 2 - step * (level + 1):.2f}"'
                f' width="{width * .8:.2f}" height="{step * .82:.2f}"/>' for level, death in enumerate(ordered)]
        out.append("</g>")
    return "".join(out) + "</svg>"


def death_list(recording: Recording, pull: Pull) -> str:
    groups: dict[tuple[str, str], list[Death]] = {}
    for death in pull.deaths:
        groups.setdefault((death.at, death.cause), []).append(death)
    out = []
    for (at, cause), group in groups.items():
        who = "".join(f'<span class="key {death.stack}"><b>{esc(death.name) or "Unknown"}</b>'
                      f' {esc(ROLE_WORDS.get(death.role, death.role).strip("?"))}</span>' for death in group)
        times = f'<span class="times">{len(group)} died</span>' if len(group) > 1 else "<span></span>"
        inner = (f'<time>{esc(at)}</time><span class="cause">{esc(capital(cause)) or "Unknown cause"}</span>{times}'
                 f'<span class="who">{who}</span>')
        moment = seconds(at)
        if pull.mp4 and moment is not None:
            href = link(watch=recording.folder, pull=pull.number, t=max(0, moment - LEAD_S))
            out.append(f'<li><a href="{href}" data-t="{moment}">{inner}</a></li>')
        else:
            out.append(f"<li><div>{inner}</div></li>")
    return f'<ol class="deaths">{"".join(out)}</ol>'


def legend(span: int) -> str:
    each = "minute" if line_every(span) == 1 else f"{line_every(span)} minutes"
    return (f'<p class="legend"><span>Deaths over the pull, a line per {each}</span><span class="key tank">Tank</span>'
            '<span class="key heal">Healer</span><span class="key">Damage dealer</span></p>')


def boss_row(slug: str, group: list[Recording]) -> str:
    newest = group[0]
    last = newest.pulls[-1] if newest.pulls else None
    kill = " kill" if last and last.killed else ""
    return (f'<li><a href="{link(boss=slug)}"><span><b>{esc(boss_name(slug))}</b>'
            f'<span class="dim">{plural(len(group), "recording")}</span></span>'
            f'<span><span class="last{kill}">{esc(last.result[0]) if last else "No video"}</span>'
            f'<span class="dim">{listed(newest.heading, when(newest.date))}</span></span>{NEXT}</a></li>')


def front_page(found: list[Recording], streams: list[Stream]) -> str:
    out = [f'<div class="top"><h1>{NAME}</h1></div>']
    if streams:
        out.append('<section class="streams" aria-label="Live now">')
        for stream in streams:
            name, detail, _ = stream.parts
            out.append(f'<a class="stream" href="{link(live=stream.camera)}"><span class="go">{PLAY}</span>'
                       f'<b>{esc(name)}</b><span class="dim"><span class="on">Live now</span> {esc(detail)}</span></a>')
        out.append("</section>")
    raids: dict[str, dict[str, list[Recording]]] = {}
    for recording in found:
        raids.setdefault(recording.raid, {}).setdefault(recording.boss, []).append(recording)
    if not raids:
        out.append('<p class="empty">No recordings yet. They show up here once a filmed raid is over.</p>')
        return document(NAME, "".join(out), FRONT_SCRIPT)
    for raid, bosses in raids.items():
        rows = "".join(boss_row(slug, group) for slug, group in bosses.items())
        out.append(f'<section class="raid"><h2>{esc(raid)}</h2><ul class="bosses">{rows}</ul></section>')
    return document(NAME, "".join(out), FRONT_SCRIPT)


def pull_row(recording: Recording, pull: Pull, base: str, span: int, tallest: int) -> str:
    number = f"Pull {pull.number}" if len(recording.pulls) > 1 else ""
    limit = "" if pull.mp4 else "VLC only" if pull.file else "no video"
    words = f'<span>{result_line(pull)}<br><span class="dim">{listed(number, pull.length, limit)}</span></span>'
    detail = f'<span class="each">{esc(pull.result[1])}</span>' if pull.result[1] else ""
    chart = death_chart(pull, span, tallest) or "<span></span>"
    vlc = html.escape(vlc_link(base + file_path(recording, pull.mp4 or pull.file)))
    if pull.mp4:
        row = (f'<a class="watch" href="{link(watch=recording.folder, pull=pull.number)}">'
               f'<span class="go" role="img" aria-label="Play">{PLAY}</span>{words}{chart}{detail}</a>'
               f'<a class="button" href="{vlc}" aria-label="Open in VLC">VLC</a>')
    elif pull.file:
        row = (f'<div class="watch"><span></span>{words}{chart}{detail}</div>'
               f'<a class="button main" href="{vlc}" aria-label="Play in VLC">VLC</a>')
    else:
        row = f'<div class="watch"><span></span>{words}{chart}{detail}</div>'
    if not pull.deaths:
        return f'<div class="pull">{row}<p class="none">No deaths</p></div>'
    return (f'<div class="pull">{row}<details><summary>{NEXT}{plural(len(pull.deaths), "death")}, '
            f'first at {esc(pull.deaths[0].at)}</summary>{death_list(recording, pull)}</details></div>')


def boss_page(found: list[Recording], slug: str, base: str) -> str:
    shown = [recording for recording in found if recording.boss == slug]
    pulls = [pull for recording in shown for pull in recording.pulls]
    span = max((pull.span for pull in pulls), default=0)
    tallest = tallest_stack(pulls, span)
    name = boss_name(slug)
    out = [f'<div class="top">{back("/", "All bosses")}</div><div class="head"><h1>{esc(name)}</h1>',
           legend(span) if any(pull.deaths for pull in pulls) else "", "</div>"]
    if not shown:
        out.append('<p class="empty">No recordings of this boss.</p>')
    for recording in shown:
        out.append(f'<section class="recording"><header><h2>{esc(recording.heading)}</h2>'
                   f'<span class="dim">{esc(capital(when(recording.date)))}</span></header>{problem_lines(recording)}')
        out += [pull_row(recording, pull, base, span, tallest) for pull in recording.pulls]
        if not recording.pulls:
            out.append('<p class="empty">No pull was cut from this recording.</p>')
        out.append("</section>")
    return document(f"{name} - {NAME}", "".join(out))


def neighbours(found: list[Recording], recording: Recording) -> str:
    playable = [each for each in found if each.boss == recording.boss and any(pull.mp4 for pull in each.pulls)]
    if recording not in playable:
        return ""
    place = playable.index(recording)
    out = []
    for label, index in (("Newer", place - 1), ("Older", place + 1)):
        if 0 <= index < len(playable):
            first = next(pull for pull in playable[index].pulls if pull.mp4)
            out.append(f'<a class="button" href="{link(watch=playable[index].folder, pull=first.number)}">{label}</a>')
    return f"<span>{' '.join(out)}</span>"


def filmed_from(pull: Pull) -> str:
    if not pull.camera or all(who == "overhead" for _, who in pull.camera):
        return ""
    first, *rest = pull.camera
    return "Filmed from " + ", ".join([first[1], *(f"{who} from {at}" for at, who in rest)])


def watch_page(found: list[Recording], folder: str, number: str, start: str, base: str) -> str:
    recording = next((each for each in found if each.folder == folder), None)
    pull = None
    if recording:
        pull = next((each for each in recording.pulls if each.number == number or not number), None)
    if not recording or not pull:
        return document(NAME, f'<div class="top">{back("/", "All bosses")}</div>'
                              '<p class="empty">This recording is gone.</p>')
    name = boss_name(recording.boss)
    result, detail = pull.result
    vlc = html.escape(vlc_link(base + file_path(recording, pull.mp4 or pull.file)))
    stage = ""
    if pull.mp4:
        source = file_path(recording, pull.mp4) + (f"#t={int(start)}" if re.fullmatch(r"\d{1,6}", start) else "")
        chart = death_chart(pull, pull.span, tallest_stack([pull], pull.span)) if pull.deaths else ""
        seek = f'<div class="seek" data-span="{pull.span}">{chart}<i class="now"></i></div>' if chart else ""
        stage = (f'<div class="stage"><video src="{html.escape(source)}" controls autoplay muted playsinline'
                 f' preload="metadata"></video>{seek}</div>')
    heading = f"{name} {recording.diff.upper()}".strip()
    summary = listed(heading, view_name(recording.view), when(recording.date), pull.length)
    about = [f'<div class="about"><div class="line"><div><h1{" class=kill" if pull.killed else ""}>{esc(result)}</h1>'
             f'<p class="dim">{summary}</p></div>',
             f'<a class="button{"" if pull.mp4 else " main"}" href="{vlc}">{"Open" if pull.mp4 else "Play"} in VLC</a>'
             if pull.mp4 or pull.file else "", "</div>"]
    if pull.mp4:
        about.append('<p class="failed" hidden>The video did not load here. Try it in VLC.</p>')
    else:
        about.append('<p class="fine">This pull has no video for the browser.</p>')
    if len(recording.pulls) > 1:
        about.append('<nav class="pulls">' + "".join(
            f'<a class="button" href="{link(watch=recording.folder, pull=each.number)}"'
            f'{" aria-current=page" if each is pull else ""}>Pull {esc(each.number)}: {esc(each.result[0])}</a>'
            for each in recording.pulls) + "</nav>")
    fine = [part for part in ("" if pull.deaths else "No deaths", detail, filmed_from(pull),
                              recording.run and f"Run {recording.run}") if part]
    about.append("".join(f'<p class="fine">{esc(part)}</p>' for part in fine))
    about.append(problem_lines(recording) + "</div>")
    hint = f"<span>Tap to play from {LEAD_S} s before</span>" if pull.mp4 and pull.deaths else ""
    fallen = (f'<section class="fallen"><h2>{plural(len(pull.deaths), "death")}{hint}</h2>'
              f'{death_list(recording, pull)}</section>' if pull.deaths else "")
    split = "split" if fallen else "split alone"
    body = (f'<div class="top">{back(link(boss=recording.boss), name)}{neighbours(found, recording)}</div>'
            f'<div class="{split}"><div class="left">{stage}{"".join(about)}</div>{fallen}</div>')
    return document(f"{name}, {result} - {NAME}", body, WATCH_SCRIPT if pull.mp4 else "", "player")


def live_page(streams: list[Stream], camera: str, base: str) -> str:
    stream = next((each for each in streams if each.camera == camera), None)
    others = "".join(
        f'<a class="button" href="{link(live=each.camera)}">Also live: {esc(" ".join(each.parts[:2]).strip())}</a>'
        for each in streams if each is not stream)
    also = f'<nav class="pulls">{others}</nav>' if others else ""
    top = f'<div class="top">{back("/", "All bosses")}</div>'
    if not stream:
        return document(f"Live - {NAME}", f'{top}<p class="empty">This stream has ended.</p>{also}')
    name, detail, slug = stream.parts
    recorded = f' under <a class="inline" href="{link(boss=slug)}">{esc(name)}</a>' if slug else ""
    body = (f'{top}<div class="stage"><video src="{html.escape(stream.path)}" controls autoplay muted playsinline>'
            f'</video></div><div class="about"><div class="line"><div><h1>{esc(name)}</h1><p class="dim">'
            f'<span class="on">Live now</span> {esc(detail)}</p></div>'
            f'<a class="button" href="{html.escape(vlc_link(base + stream.path))}">Open in VLC</a></div>'
            '<p class="failed unsupported" hidden>This browser cannot play the live stream. In VLC on this computer,'
            f' open the network stream <code>{esc(base + stream.path)}</code></p>'
            f'<p class="failed ended" hidden>The stream has ended. The recording shows up{recorded} once it is cut.</p>'
            f'{also}</div>')
    return document(f"Live: {name} - {NAME}", body, LIVE_SCRIPT, "player")


def page(found: list[tuple[str, dict]], streams: list[Stream], base: str, query: str = "") -> str:
    asked = {key: values[0] for key, values in urllib.parse.parse_qs(query, keep_blank_values=True).items()}
    recordings = [Recording.read(folder, info) for folder, info in found]
    if "live" in asked:
        return live_page(streams, asked["live"], base)
    if "watch" in asked:
        return watch_page(recordings, asked["watch"], asked.get("pull", ""), asked.get("t", ""), base)
    if "boss" in asked:
        return boss_page(recordings, asked["boss"], base)
    return front_page(recordings, streams)
