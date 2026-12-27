import pickle, pathlib, statistics as st, collections, math
H = pathlib.Path(__file__).parent
P = pickle.load(open(H / "p1.pkl", "rb"))
C = (503.63, -2124.66)
med = lambda v: st.median(v) if v else float("nan")
def rng(v): return f"{med(v):.1f} ({min(v):.1f}-{max(v):.1f})" if v else "-"
bins = collections.Counter(p["hdr"]["bin"] for p in P); print("builds", bins, "pulls", len(P))
print("phase one end s", rng([p["stop"]/1000 for p in P]), "traps", rng([len(p["traps"]) for p in P]))
gaps = []
for p in P:
    t = [s[0] for s in p["snaps"] if 0 <= s[0] <= p["stop"]]
    g = max(b-a for a, b in zip(t, t[1:])); gaps.append(g)
print("largest snapshot gap ms", rng(gaps), sum(g > 2000 for g in gaps))
print("steps: count", rng([len([s for s in p["steps"] if s["t"] <= p["stop"]]) for p in P]), "causes",
      collections.Counter(s["cause"] for p in P for s in p["steps"] if s["t"] <= p["stop"]),
      "last step at s", rng([max(s["t"] for s in p["steps"])/1000 for p in P]))
roles = collections.defaultdict(lambda: collections.defaultdict(list))
rule = collections.defaultdict(lambda: [0, 0.0, 0.0, collections.Counter(), collections.Counter()])
for p in P:
    per = collections.defaultdict(lambda: [0, 0, 0, 0, 0])
    for g, (role, s, w) in p["stand"].items():
        if s[0] + w[0] < 5000: continue
        x = per[role]; x[0] += 1; x[1] += s[0]; x[2] += s[1]; x[3] += w[0]; x[4] += w[1]
    yd = collections.Counter()
    for w in p["walks"]:
        role = p["roles"][w["g"]]; yd[role] += w["yd"]
        r = rule[w["rule"], role]; ms = w["b"] - w["a"]
        r[0] += 1; r[1] += w["yd"]; r[2] += ms / 1000; r[3][w["v"]] += ms / 1000; r[4][w["why"]] += ms / 1000
    for role, (n, s, sb, w, wb) in per.items():
        d = roles[role]; d["n"].append(n); d["share"].append(100*w/(s+w)); d["s a bot"].append(w/n/1000); d["yd a bot"].append(yd[role]/n)
        d["busy stand"].append(100*sb/s); d["busy walk"].append(100*wb/max(w, 1)); d["cast s lost a bot"].append((sb/s - wb/max(w,1))*w/n/1000)
for role, d in roles.items(): print(role, {k: rng(v) for k, v in d.items()})
n = len(P)
for (ru, ro), r in sorted(rule.items(), key=lambda kv: -kv[1][2])[:22]:
    tot = sum(r[3].values())
    print(f"{ru:32} {ro:7} walks/pull {r[0]/n:6.1f} yd/walk {r[1]/r[0]:5.1f} s/pull {r[2]/n:6.1f} ", {k: f"{v/tot:.0%}" for k, v in r[3].most_common()}, {k: f"{v/tot:.0%}" for k, v in r[4].most_common(4)})
# hits and deaths in phase one
hits = collections.Counter(); amt = collections.Counter(); hp = collections.defaultdict(set)
for p in P:
    ros = set(p["roles"])
    for d in p["dmg"]:
        if d["t"] <= p["stop"] and d["d"] in ros:
            k = (p["entries"].get(d["s"], d["s"] if d["s"] < 1000 else "player"), p["spells"].get(d["sp"], d["sp"]), d["sp"])
            hits[k] += 1; amt[k] += d["a"]; hp[k].add(p["file"])
for k, v in hits.most_common(16): print(k, v, f"{amt[k]/1e6:.1f}M", len(hp[k]))
dc = collections.Counter(); roledead = collections.Counter(); perpull = []
for p in P:
    c = 0
    for t, g in p["deaths"]:
        if t <= p["stop"]:
            dc[p["mech"].get((g, t)) or "?"] += 1; roledead[p["roles"].get(g)] += 1; c += 1
    perpull.append(c)
print("deaths in p1", rng(perpull), dc.most_common(12), roledead)
print("trap knock hits", [(p["file"][:7], round(d["t"]/1000,1), p["roles"].get(d["d"])) for p in P for d in p["dmg"] if d["sp"] == 73529 and d["t"] <= p["stop"]])
