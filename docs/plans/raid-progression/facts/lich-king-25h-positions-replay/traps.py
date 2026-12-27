import pickle, pathlib, statistics as st, collections, math, bisect
H = pathlib.Path(__file__).parent
P = pickle.load(open(H / "p1.pkl", "rb"))
C = (503.63, -2124.66)
def pol(a, r): return (C[0]+r*math.cos(math.radians(a)), C[1]+r*math.sin(math.radians(a)))
O = [pol(*x) for x in [(139,33),(106,32),(77,30),(47,31),(15,33),(345,30),(313,32),(284,32),(264,43)]]
M = [pol(*x) for x in [(175,38),(150,27),(114,22),(70,18),(22,20),(337,19),(289,19),(250,24),(239,32)]]
I = [pol(*x) for x in [(147,16),(75,8),(26,14),(344,15),(302,16),(272,19),(250,24),(239,32),(234,42),(230,50)]]
d = lambda a, b: math.hypot(a[0]-b[0], a[1]-b[1])
if __name__ == "__main__":
    print("O steps", [round(d(a,b)) for a,b in zip(O,O[1:])]); print("M steps", [round(d(a,b)) for a,b in zip(M,M[1:])], round(sum(d(a,b) for a,b in zip(M,M[1:]))))
    print("I steps", [round(d(a,b)) for a,b in zip(I,I[1:])])
    print("rows M x O");
    for i, m in enumerate(M): print(f"M{i+1}", [round(d(m,o)) for o in O], "| I", [round(d(m,x)) for x in I])
    print("C-O", [round(d(C,o)) for o in O])
    aim = collections.Counter(); near = collections.Counter(); tot = 0; alive = []; ex = []
    dist_t = []; who = collections.Counter(); inner = collections.defaultdict(list)
    late = 0; allspot = []
    for p in P:
        last = collections.defaultdict(list)
        notes = {k: [(n["t"], tuple(map(float, n["txt"].split(",")[:2]))) for n in p["notes"] if n["k"] == k and "," in n["txt"]] for k in ("lk.outer", "lk.middle", "lk.inner")}
        def place(k, t):
            r = [x for x in notes[k] if x[0] <= t]; return r[-1][1] if r else None
        tc = [c for c in p["casts"] if c["sp"] in (73539, 73540)]
        if p is P[0]: print("trap casts", [(c["t"], c["sp"], c.get("ct"), c.get("tgt")) for c in tc][:6], [ (x["t"], x["spot"]) for x in p["traps"]][:3])
        ts = [s[0] for s in p["snaps"]]
        life = collections.defaultdict(list)
        for t, rows in p["snaps"]:
            for g, r in rows.items():
                if p["entries"].get(g) == 39137: life[g].append(t)
        for x in p["traps"]:
            alive.append((life[x["trap"]][-1] - life[x["trap"]][0]) / 1000)
            i = bisect.bisect_right(ts, x["t"] - 1) - 1
            rows = p["snaps"][i][1]
            best = min(((d(r[1:3], x["spot"]), g) for g, r in rows.items() if g in p["roles"] and r[5] > 0))
            who[p["roles"][best[1]]] += 1; dist_t.append(best[0])
            ds = {k: d(x["spot"], place(k, x["t"] - 60)) for k in notes if place(k, x["t"] - 60)}
            key = tuple(sorted(k[3] for k, v in ds.items() if v < 10.5)); near[key] += 1; tot += 1
            for k, v in ds.items(): inner[k].append(v)
            if ds.get("lk.middle", 99) < 10.5: allspot.append(ds["lk.middle"])
    print("trap life s", st.median(alive), min(alive), max(alive))
    print("aimed at", who, "nearest bot at landing yd", st.median(dist_t), max(dist_t)); print("within 10.5 of", near, tot)
    print("dist to middle place for those <10.5", sorted(round(x,1) for x in allspot)[::8])
