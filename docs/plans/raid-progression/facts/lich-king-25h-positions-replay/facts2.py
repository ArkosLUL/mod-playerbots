import collections, statistics as st, bisect
from traps import P, d, O, M, I
reach = collections.defaultdict(list)
for p in P:
    for (k, e), v in p["reach"].items():
        if e in (36597, 37698): reach[k, e].append(v)
print({k: (round(st.median(v),1), round(min(v),1), round(max(v),1)) for k, v in reach.items()})
sp = [w["yd"]/((w["b"]-w["a"])/1000) for p in P for w in p["walks"] if w["rule"] == "icc lich king stand" and w["yd"] > 10 and p["roles"][w["g"]] in ("ranged", "heal")]
print("yd/s on a stand walk", st.median(sp))
# reaction: trap first seen -> the aimed camp bot's first movement; and recorded row durations
react = []
pets = collections.defaultdict(lambda: [0, 0, 0])
for p in P:
    ts = [s[0] for s in p["snaps"]]
    camp = {g for g, r in p["roles"].items() if r in ("ranged", "heal")}
    for x in p["traps"]:
        for w in p["walks"]:
            if w["g"] in camp and 0 <= w["a"] - x["t"] < 3000 and d(w["o"], x["spot"]) < 3: react.append(w["a"] - x["t"])
    for t, rows in p["snaps"]:
        if not 10000 < t < p["stop"]: continue
        for g, r in rows.items():
            own = p["owners"].get(g)
            if own in camp and own in rows and p["entries"].get(g) not in (39137,):
                k = pets[p["names"].get(g) or p["entries"].get(g)]
                k[0] += 1; k[1] += d(r[1:3], rows[own][1:3]) < 8; k[2] += 1 if r[8] else 0
print("reaction ms", st.median(react), len(react))
print("pets of camp: samples, share within 8 yd of the owner");
for k, v in sorted(pets.items(), key=lambda kv: -kv[1][0])[:12]: print(k, v[0], f"{v[1]/v[0]:.0%}")
dur = collections.defaultdict(list)
for p in P:
    q = [0] + [s["t"] for s in p["steps"]] + [p["stop"]]
    for i, (a, b) in enumerate(zip(q, q[1:])): dur[i].append((b-a)/1000)
print({k: round(st.median(v), 1) for k, v in dur.items()})
# distances today: camp bot to him, to nearest held Shambling, healers to tanks
dist = collections.defaultdict(list)
for p in P:
    for t, rows in p["snaps"][::4]:
        if not 20000 < t < p["stop"]: continue
        him = next((r for g, r in rows.items() if p["entries"].get(g) == 36597), None)
        sh = [r for g, r in rows.items() if p["entries"].get(g) == 37698 and r[5] > 0]
        for g, role in p["roles"].items():
            r = rows.get(g)
            if role not in ("ranged", "heal") or not r or r[5] <= 0: continue
            if him: dist[role, "him"].append(d(r[1:3], him[1:3]))
            if sh: dist[role, "nearest Shambling"].append(min(d(r[1:3], s[1:3]) for s in sh))
for k, v in dist.items(): v.sort(); print(k, [round(v[int(q*len(v))], 1) for q in (.05, .25, .5, .75, .95)])
sw = collections.Counter();
for p in P:
    for q in p["dmg"]:
        if q["sp"] == 73796 and q["t"] <= p["stop"]: sw[p["roles"].get(q["d"])] += 1
print("Shockwave hits by role", sw, "casts", sum(1 for p in P for r in p["shock"] if r["cast"] <= p["stop"]))
print(P[0]["shock"][0])
pl = collections.Counter();
for p in P:
    for a in p["auras"]:
        if a["sp"] in (70337, 73912, 73913, 73914) and not a.get("r") and a["t"] <= p["stop"]: pl[p["roles"].get(a["d"])] += 1
print("plagues on", pl)
print("camp size", collections.Counter(sum(r in ("ranged","heal") for r in p["roles"].values()) for p in P))
