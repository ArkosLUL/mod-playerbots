from final import *
import sim
key = lambda U: tuple(sorted(collections.Counter((m["c"], m.get("s"), m["r"]) for m in U.p["roster"]).items()))
names = {k: "ABC"[i] for i, k in enumerate(sorted({key(U) for U in US}, key=str))} if len({key(U) for U in US}) <= 3 else None
print("roster kinds", collections.Counter(key(U) for U in US).values())
if __name__ == "__main__":
    src = open("sim.py").read()
    a = go(Layout("today's stops, slides simulated", T(1,2,3,4,5,6,6,7,8,9), slide=True))[0]
    b = go(Layout("engage M3, slides as today", T(3,3,3,4,5,6,6,7,8,9), engage=M[2], slide=True))[0]
    old = sim.slid
    sim.slid = lambda base, now, traps, others: old(base, now, [z for z in traps if d(now, z) < 7 or d(z, now) >= 10.5], others) if min((d(now, z) for z in traps), default=99) < 7 else now
    c7 = go(Layout("engage M3, slide only under 7 yd", T(3,3,3,4,5,6,6,7,8,9), engage=M[2], slide=True))[0]
    sim.slid = old
    n = go(Layout("engage M3, no slides", T(3,3,3,4,5,6,6,7,8,9), engage=M[2]))[0]
    rec = recorded()
    for k in sorted({key(U) for U in US}, key=str):
        ix = [i for i, U in enumerate(US) if key(U) == k]
        print(len(ix), "pulls", {r: tuple(round(st.median(x[r,"s"][i] for i in ix), 1) for x in (rec, a, b, n)) for r in CAMP}, "(recorded, today replayed, M3 with slides, M3 no slides)")
    for r in CAMP: print(r, "casting s saved a bot", round(st.median([x-y for x, y in zip(a[r,"s"], n[r,"s"])])*(.477 if r == "ranged" else .518), 1), "with slides", round(st.median([x-y for x, y in zip(a[r,"s"], b[r,"s"])])*(.477 if r == "ranged" else .518), 1))
