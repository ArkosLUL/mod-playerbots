"""What moved the camp's place, and the walking each move caused."""
import pickle, statistics as st, collections, bisect
from traps import P, d, M
def changes(p):
    out = []; last = None
    for n in sorted((n for n in p["notes"] if n["k"] == "lk.middle"), key=lambda n: n["t"]):
        s = tuple(map(float, n["txt"].split(",")[:2]))
        if last is None or d(s, last) > 0.3: out.append((n["t"], s)); last = s
    return out
def stepfor(p):
    return {s["t"]: s for s in p["steps"]}
if __name__ == "__main__":
    p = P[0]
    print("middle", [(round(t/1000,1), min(range(9), key=lambda i: d(s, M[i]))+1, round(min(d(s, m) for m in M),1)) for t, s in changes(p) if t <= p["stop"]+3000])
    print("steps", [(round(s["t"]/1000,1), s["row"], s["cause"]) for s in p["steps"]]); print("traps", [round(x["t"]/1000,1) for x in p["traps"]])
    g = next(g for g, r in p["roles"].items() if r == "ranged")
    print("stand", [(round(n["t"]/1000,1), n["txt"]) for n in p["notes"] if n["g"] == g and n["k"] == "lk.stand"][:40])
    print("walks", [(round(w["a"]/1000,1), w["rule"][-12:], round(w["yd"]), w["v"], w["why"]) for w in p["walks"] if w["g"] == g])
    agg = collections.defaultdict(lambda: collections.defaultdict(list)); nev = collections.Counter()
    for p in P:
        ch = changes(p); ts = [c[0] for c in ch]
        landing = [(x["t"], x["spot"]) for x in p["traps"]]
        kinds = []
        for i, (t, s) in enumerate(ch):
            if i == 0: kinds.append("start"); continue
            prev = ch[i-1][1]
            step = min((abs(q["t"]-t), q["row"], q["cause"], q["t"]) for q in p["steps"])
            tr = [x for x in landing if -2500 < x[0]-t < 1500]
            atcamp = tr and min(d(x[1], prev) for x in tr) < 10.5
            if step[0] < 700: k = ("step, trap at camp" if atcamp else "step, trap only at melee or pile") if step[2] == "trap" else "step for health"
            else: k = "slide, trap at camp" if atcamp else "slide or back, other"
            kinds.append(k)
            if t <= p["stop"]: nev[k] += 1
        per = collections.defaultdict(lambda: [0.0, 0.0, 0]); alive = collections.Counter()
        for w in p["walks"]:
            r = p["roles"][w["g"]]
            if r not in ("ranged", "heal"): continue
            if w["rule"] == "icc lich king stand":
                i = bisect.bisect_right(ts, w["a"]+300) - 1
                k = kinds[i] if i >= 0 else "start"
                if i >= 0 and w["a"] - ts[i] > 9000: k = "none in 9 s before"
                if w["a"] < 17000: k = "engage to M1"
            else: k = w["rule"]
            x = per[r, k]; x[0] += w["yd"]; x[1] += (w["b"]-w["a"])/1000; x[2] += 1
        for r in ("ranged", "heal"):
            n = sum(v == r for v in p["roles"].values())
            for k in set(kinds) | {"engage to M1", "none in 9 s before", "icc lich king plague walk", "icc lich king shadow trap", "start"}:
                x = per.get((r, k), [0, 0, 0]); agg[r, k]["s"].append(x[1]/n); agg[r, k]["yd"].append(x[0]/n)
    print({k: round(v/len(P), 1) for k, v in nev.items()}, "events a pull")
    for (r, k), v in sorted(agg.items(), key=lambda kv: (kv[0][0], -sum(kv[1]["s"]))):
        print(f"{r:7} {k:36} mean s a bot a pull {sum(v['s'])/len(P):5.1f}  yd {sum(v['yd'])/len(P):6.1f}")
    for r in ("ranged","heal"): print(r, "sum s", round(sum(sum(v["s"]) for (a, k), v in agg.items() if a == r)/len(P), 1))
