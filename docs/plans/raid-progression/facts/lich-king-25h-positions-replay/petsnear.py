"""Did pets stand on armed traps, and did those traps go off? Life of each trap against who came within 3 yd."""
import collections
from traps import P, d
c = collections.Counter(); ex = []; within = collections.Counter()
for p in P:
    traps = {x["trap"]: x for x in p["traps"]}
    vis = collections.defaultdict(list)
    for t, rows in p["snaps"]:
        for g in rows:
            if g in traps: vis[g].append(t)
    for g, x in traps.items():
        a, b = vis[g][0], vis[g][-1]
        who = collections.Counter(); inten = collections.Counter()
        for t, rows in p["snaps"]:
            if a + 5000 < t <= min(b, p["stop"]):
                for q, r in rows.items():
                    if q == g or p["entries"].get(q) in (39137, 36597, 37698, 37695) or r[5] <= 0: continue
                    dd = d(r[1:3], x["spot"])
                    lab = p["roles"].get(q) or f"pet {p['entries'].get(q)}"
                    if dd < 3: who[lab] += 1
                    if dd < 10 and q in p["roles"]: inten[lab] += 1
        fired = b < p["stop"] - 1000 and b - a < 57000
        c["fired" if fired else "quiet", "stood in 3 yd" if who else "nobody in 3 yd"] += 1
        if who: ex.append((fired, dict(who)))
        if inten: c["trap with a member within 10 yd after arming"] += 1
print(c); print("quiet traps with a pet within 3 yd after arming", sum(1 for f, w in ex if not f and any(k.startswith("pet") for k in w)), "fired", [w for f, w in ex if f]); print("a member in 3 yd, quiet", [w for f, w in ex if not f and any(not k.startswith("pet") for k in w)])
