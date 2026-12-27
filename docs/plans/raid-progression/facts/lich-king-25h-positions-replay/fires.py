"""Which phase one traps ended early (set off), by whom, and who stood within 10 yd then."""
import collections, bisect, statistics as st
from traps import P, d
rows_ = []; aimoff = []; tot = 0
short = collections.Counter(); totem_near = collections.Counter()
for p in P:
    ts = [s[0] for s in p["snaps"]]
    life = collections.defaultdict(list)
    for t, rows in p["snaps"]:
        for g, r in rows.items():
            if p["entries"].get(g) == 39137: life[g].append(t)
    sham = {g for g, c in p["classes"].items() if c == 7}
    for x in p["traps"]:
        tot += 1
        a, b = life[x["trap"]][0], life[x["trap"]][-1]
        tc = [c for c in p["casts"] if c["sp"] == 73539 and -5500 < c["t"] - a < 500]
        if tc:
            c = tc[-1]
            for lab, tt in (("cast", c["t"]), ("+500", c["t"]+500)):
                i = bisect.bisect_right(ts, tt) - 1
                r = p["snaps"][i][1].get(c.get("tgt"))
                if r: aimoff.append((lab, d(r[1:3], x["spot"]), a - c["t"]))
        if b - a < 57000 and b < p["stop"] - 1000:
            i = bisect.bisect_right(ts, b) - 1
            rr = p["snaps"][i][1]
            near = sorted((round(d(r[1:3], x["spot"]), 1), p["roles"].get(g) or ("pet" if g in p["owners"] or g >> 32 == 2 else p["entries"].get(g))) for g, r in rr.items() if g != x["trap"] and r[5] > 0 and d(r[1:3], x["spot"]) < 10)
            in10 = sum(1 for _, r in near if r in ("ranged", "heal", "melee", "tank"))
            shoff = min((d(q[1:3], x["spot"]) for g in sham for j in range(max(0, bisect.bisect_right(ts, a) - 1), i + 1) for q in [p["snaps"][j][1].get(g)] if q), default=99)
            rows_.append((p["file"][:7], round(a/1000,1), round((b-a)/1000,1), in10, round(shoff,1), near[:4]))
print("traps", tot, "ended early", len(rows_))
for r in rows_: print(r)
for lab in ("cast", "+500"):
    v = [y for l, y, _ in aimoff if l == lab]; print("aimed bot to trap at", lab, st.median(v), sorted(v)[int(.9*len(v))])
print("cast to first snapshot ms", st.median([z for l, _, z in aimoff]), max(z for l,_,z in aimoff))
