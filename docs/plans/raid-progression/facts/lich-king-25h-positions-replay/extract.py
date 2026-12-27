"""Reads each pull once and keeps what phase one needs in p1.pkl."""
import sys, pathlib, pickle, re, time, collections
sys.path[:0] = ["tools/raidtest", "tools/botobs"]
from raidobs.trace import Trace, combat_deaths, roster_guids
from raidobs.validity import inspect
from raidobs.walks import judge_of
from pulls import hook_reader

HERE = pathlib.Path(__file__).parent
LOGS = pathlib.Path("G:/DevStuff/GitHub/azerothcore-wotlk-pb/env/dist/logs/botobs")
text = (HERE / "pack.md").read_text(encoding="utf-8")
files = sorted(set(re.findall(r"631_\d+_the-lich-king_\d+\.ndjson", text)))
if len(sys.argv) > 1:
    files = files[:int(sys.argv[1])]
R = hook_reader("the-lich-king")
KEEP = {36597, 37698, 37695, 39137}
out = []
for name in files:
    t0 = time.time()
    trace = Trace(LOGS / name)
    facts, warnings = inspect(trace, None)
    phases = R.icc.phase_steps(trace)
    one = [(a, b) for v, a, b in phases if v == "one"]
    later = [a for v, a, b in phases if v != "one" and a > 5000]
    casts = trace.of("cast")
    winters = [c["t"] for c in casts if c.get("sp") in R.FIRST_WINTER]
    stop = min(later + winters) if later + winters else trace.records[-1]["t"]
    roster = roster_guids(trace)
    judge = judge_of(R, trace, stop)
    walks = [dict(g=w.guid, rule=w.rule, a=w.start, b=w.stop, o=w.origin, e=w.end, yd=w.yards, v=w.verdict, why=w.why)
             for w in judge.run()]
    snaps = []
    for s in trace.of("snap"):
        if not -2000 <= s["t"] <= stop + 40000:
            continue
        rows = {r[0]: r[:14] for r in s.get("u", []) if r[0] in roster or trace.entries.get(r[0]) in KEEP or (r[0] >> 32) == 2 or r[0] in trace.owners}
        snaps.append((s["t"], rows))
    P = dict(file=name, hdr={k: trace.header.get(k) for k in ("bin", "ts", "diff", "v")}, roster=trace.header["roster"],
             warnings=[w for w in warnings], phases=phases, stop=stop, winters=winters,
             names={g: trace.name(g) for g in roster}, roles={g: trace.role(g) for g in roster},
             classes={g: trace.classes.get(g) for g in roster}, entries={g: e for g, e in trace.entries.items()},
             owners=dict(trace.owners), snaps=snaps, walks=walks,
             stand={g: (b.role, tuple(b.standing), tuple(b.walking)) for g, b in judge.bots.items()},
             reach=dict(judge.reach.known),
             dmg=[d for d in trace.of("dmg") if d["t"] <= stop + 25000],
             casts=[c for c in casts if c["t"] <= stop + 25000 and (not c.get("tr") or c["s"] not in roster)],
             heals=[(h["t"], h.get("s"), h["d"], h["sp"], h["a"], h.get("oh", 0), h.get("hp")) for h in trace.of("heal") if h["t"] <= stop],
             auras=[a for a in trace.of("aura") if a["t"] <= stop + 25000 and a["sp"] in set(R.INFEST + R.NECROTIC_PLAGUE + R.PLAGUE_JUMPED)],
             notes=[n for n in trace.of("note") if n["t"] <= stop + 25000 and n["k"].startswith("lk.")],
             deaths=[(d["t"], d["g"]) for d in combat_deaths(trace)], mech=R.death_mechanics(trace) if hasattr(R, "death_mechanics") else {},
             steps=R.ring_steps(trace), traps=R.trap_landings(trace), spells={i: trace.spell(i) for i in {d["sp"] for d in trace.of("dmg")}},
             maxhp={g: trace.maxhp_at(g, 30000) for g in roster},
             shock=[r for r in R.shockwave_rows(trace)], end=trace.of("end"))
    out.append(P)
    print(name, "stop", stop, "traps", len(P["traps"]), "warn", warnings, f"{time.time()-t0:.1f}s", flush=True)
    del trace, judge
    time.sleep(1)
with open(HERE / "p1.pkl", "wb") as f:
    pickle.dump(out, f)
