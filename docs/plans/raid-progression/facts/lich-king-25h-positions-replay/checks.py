from final import *
import re
# 1 the one trap that went off
for U in US:
    p = U.p
    if p["file"].startswith("631_108_"):
        hits = [q for q in p["dmg"] if q["sp"] == 73529]
        for q in hits:
            a, b = U.at(q["d"], q["t"]-300), U.at(q["d"], q["t"]+4000)
            print("thrown", p["names"][q["d"]], p["roles"][q["d"]], "dmg", q["a"], "from r", round(d(a[1:3], C)), "to r", round(d(b[1:3], C)) if b else None, "hp after", b and b[5])
        print(" deaths there", [(t, p["roles"].get(g)) for t, g in p["deaths"]][:4], "stop", U.stop)
print("phase one deaths", [(U.p["file"][4:7], round(t/1000), U.p["roles"].get(g), next((U.p["spells"].get(q["sp"], q["sp"]) for q in reversed(U.p["dmg"]) if q["d"] == g and q["t"] <= t), None)) for U in US for t, g in U.p["deaths"] if t <= U.stop])
# 2 the verdict "needed for a trap" when only its 3 yd counts
tot = collections.Counter()
for U in US:
    for w in U.p["walks"]:
        if U.p["roles"][w["g"]] in CAMP and w["rule"] == "icc lich king stand" and w["why"] == "Shadow Trap" and w["v"] == "hit":
            z = [spot for tv, tc, who, spot, end in U.traps if tv <= w["a"]+8000 and end > w["a"]]
            m = min(d(w["o"], s) for s in z); ms = w["b"]-w["a"]
            tot["all"] += ms; tot["3"] += m < 3; tot["ms<3"] += ms*(m < 3); tot["ms<5"] += ms*(m < 5)
print("camp stand-walk time called needed for a trap: origin within 3 yd", f"{tot['ms<3']/tot['all']:.0%}", "within 5 yd", f"{tot['ms<5']/tot['all']:.0%}")
# 3 designs by roster class counts
des = {}
for U in US:
    n = next(iter(U.p["names"].values())); des[U.p["file"]] = n[3:-2]
print(collections.Counter(des.values()))
def pool(s):
    v = 0
    for c in s: v = v*26 + ord(c)-96
    return v
D = {f: "ABC"[(pool(s)-1) % 3] for f, s in des.items()}; print(collections.Counter(D.values()))
L = Layout("engage M3, no slides", T(3,3,3,4,5,6,6,7,8,9), engage=M[2])
base, _ = go(Layout("today's stops, slides simulated", T(1,2,3,4,5,6,6,7,8,9), slide=True)); new, runs = go(L)
recs = recorded()
for k in "ABC":
    ix = [i for i, U in enumerate(US) if D[U.p["file"]] == k]
    print(k, len(ix), {r: (round(st.median(recs[r,"s"][i] for i in ix), 1), round(st.median(base[r,"s"][i] for i in ix), 1), round(st.median(new[r,"s"][i] for i in ix), 1)) for r in CAMP}, "(recorded, replayed, draft)")
print("replay off recorded per pull", {r: f"{st.median([b/a-1 for a, b in zip(recs[r,'s'], base[r,'s'])]):+.0%} ({min(b/a-1 for a, b in zip(recs[r,'s'], base[r,'s'])):+.0%} to {max(b/a-1 for a, b in zip(recs[r,'s'], base[r,'s'])):+.0%})" for r in CAMP})
# 4 the Shockwaves the draft puts members in
for U, o in zip(US, runs):
    for c in U.p["shock"]:
        t = c["cast"]+1250
        if t >= U.stop: continue
        s = U.p["snaps"][bisect.bisect_right(U.ts, t)-1][1].get(c["unit"])
        if not s: continue
        hit = [(U.p["roles"][g], round(d(tr[t//500][1], s[1:3]), 1)) for g, tr in o["track"].items() if t//500 < len(tr) and (d(tr[t//500][1], s[1:3]) < 2 or d(tr[t//500][1], s[1:3]) < 21.5 and off(math.atan2(tr[t//500][1][1]-s[2], tr[t//500][1][0]-s[1]), s[4]) < math.radians(52))]
        if hit: print("cone", U.p["file"][:8], t/1000, "row", U.row(t), hit, "victim", U.p["roles"].get(c["victim"]), c["duty"], "landed on", sum(1 for q in U.p["dmg"] if q["sp"] == 73796 and abs(q["t"]-t) < 700))
# 5 traps on the camp in rows 0-2 and at the end
c = collections.Counter()
for U in US:
    for tv, tc, who, spot, end in U.traps:
        if who in U.camp: c[U.row(tc)] += 1
print("traps aimed at the camp by row before the step", dict(sorted(c.items())), "a pull", sum(c.values())/28)
