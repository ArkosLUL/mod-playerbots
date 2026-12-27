"""Walks, and what else a layout costs the camp: reach, Shockwave, plague run, Infest, crowding."""
import collections, math, statistics as st, bisect, pickle, sys
from traps import P, d, O, M, I, pol, C
from sim import *

DESIGN = {}
CLS_HUNTER = 3
def away_of(inner, outer, middle):
    x = y = 0
    for q in (outer, middle):
        a = math.atan2(q[1]-inner[1], q[0]-inner[0]); x -= math.cos(a); y -= math.sin(a)
    return math.atan2(y, x)
def off(a, b): return abs((a-b+math.pi) % (2*math.pi) - math.pi)

def metrics(U, o, L):
    p = U.p; m = collections.Counter(); lists = collections.defaultdict(list)
    ent = p["entries"]; notes = [(n["t"], n["g"], n["txt"]) for n in p["notes"] if n["k"] == "lk.tank"]
    tanks = [g for g, r in p["roles"].items() if r == "tank"]
    shm = [g for g, e in ent.items() if e == 37698]
    samples = {}
    for g, tr in o["track"].items():
        for t, q, w in tr: samples.setdefault(t, {})[g] = (q, w)
    for t, rows in samples.items():
        if t < 12000: continue
        i = bisect.bisect_right(U.ts, t) - 1; snap = p["snaps"][i][1]
        him = snap.get(U.him)
        if not him: continue
        holder = him[7]; hr = snap.get(holder) if p["roles"].get(holder) == "tank" else None
        others = [snap[x] for x in tanks if x in snap and x != holder and snap[x][5] > 0]
        shs = [snap[x] for x in shm if x in snap and snap[x][5] > 0]
        spots = [q for q, _ in rows.values()]
        for g, (q, w) in rows.items():
            role = p["roles"][g]
            if role == "ranged":
                reach = 38.5 if p["classes"][g] == CLS_HUNTER else 33.5
                m["r"] += 1; m["r far"] += d(q, him[1:3]) > reach
            else:
                m["h"] += 1; m["h walk"] += w
                m["h far holder"] += bool(hr) and d(q, hr[1:3]) > 38.5
                m["h far free"] += bool(others) and min(d(q, x[1:3]) for x in others) > 38.5
            if shs:
                near = min(shs, key=lambda s: d(s[1:3], q)); dd = d(near[1:3], q)
                m["s"] += 1; m["s near"] += dd < 8
                m["s cone"] += any(d(s[1:3], q) < 20 and off(math.atan2(q[1]-s[2], q[0]-s[1]), s[4]) < math.radians(52) for s in shs if s[7] in p["roles"])
        lists["12.5 yd neighbours"].append(st.mean(sum(1 for z in spots if d(q, z) <= 12.5) - 1 for q in spots))
    for c in p["shock"]:
        t = c["cast"] + 1250
        if t >= U.stop: continue
        i = bisect.bisect_right(U.ts, t) - 1; s = p["snaps"][i][1].get(c["unit"])
        k = min(samples, key=lambda x: abs(x-t))
        if not s: continue
        face = s[4]; inn, out = U.last(U.inner, t), U.last(U.outer, t)
        turned = 0
        if c["duty"] == "free":
            a0 = away_of(inn, out, U.last(U.middle, t)); a1 = away_of(inn, out, L.place(U, t))
            if off(face, a0) < math.radians(60): turned = (a1 - a0)
        for lab, f in (("held facing as recorded", face), ("facing turned with the layout", face+turned)):
            hit = sum(1 for q, _ in samples[k].values() if d(q, s[1:3]) < 2 or d(q, s[1:3]) < 21.5 and off(math.atan2(q[1]-s[2], q[0]-s[1]), f) < math.radians(52))
            m["shock", lab] += hit; m["shockcasts", lab] += hit > 0
    for a in p["auras"]:
        if a["sp"] in (70337, 73912, 73913, 73914) and not a.get("r") and a["t"] < U.stop and p["roles"].get(a["d"]) in CAMP:
            k = min(samples, key=lambda x: abs(x-a["t"])); q = samples[k].get(a["d"])
            i = bisect.bisect_right(U.ts, a["t"]) - 1; snap = p["snaps"][i][1]
            s = [snap[x] for x in shm if x in snap and snap[x][5] > 0]
            if q and s: lists["plague run"].append(max(0, min(d(q[0], x[1:3]) for x in s) - 14.5))
    for t in U.land:
        for g in U.camp:
            if p["roles"][g] != "heal": continue
            w = [x[2] for x in o["track"][g] if t <= x[0] < t+5000]
            m["inf"] += len(w); m["inf walk"] += sum(w)
    for tv, s, who in o["traps"]:
        t = tv
        k = min(samples, key=lambda x: abs(x-t))
        n = sum(1 for g, (q, _) in samples[k].items() if d(q, s) < TRIG)
        if who in U.camp: lists["camp members within 5 yd of a trap on the camp"].append(n)
        lists["live"].append(1)
    # live traps near the places of him and of the pile
    for t in range(0, U.stop, 1000):
        lv = [s for tv, s, who in o["traps"] if tv <= t < tv+60000 and tv+16000 < t]
        for lab, rows in (("old trap by his place", U.outer), ("old trap by the pile", U.inner)):
            m[lab] += any(d(s, U.last(rows, t)) < 7 for s in lv)
        m["sec"] += 1
    return m, lists

def report(L, pulls=US):
    rec, runs = summary(L, pulls)
    M_, X = collections.Counter(), collections.defaultdict(list); per = []
    for U, o in zip(pulls, runs):
        m, l = metrics(U, o, L); M_.update(m); per.append(m)
        for k, v in l.items(): X[k] += v
    m = M_
    q = lambda v, f: sorted(v)[int(f*(len(v)-1))] if v else float("nan")
    print(f"    ranged out of his reach {m['r far']/m['r']:.1%}, healers off his tank {m['h far holder']/m['h']:.1%}, off the free tank {m['h far free']/m['h']:.1%},"
          f" healers walking {m['h walk']/m['h']:.1%}, in the 5 s after an Infest {m['inf walk']/max(1,m['inf']):.1%}")
    print(f"    within 8 yd of a Shambling {m['s near']/m['s']:.1%}, in a cone {m['s cone']/m['s']:.1%}; Shockwave: members in it {m['shock','held facing as recorded']} in {m['shockcasts','held facing as recorded']} casts (turned: {m['shock','facing turned with the layout']} in {m['shockcasts','facing turned with the layout']})")
    print(f"    plague run to a Shambling yd median {q(X['plague run'],.5):.0f} p90 {q(X['plague run'],.9):.0f} over 24.5: {sum(x>24.5 for x in X['plague run'])} of {len(X['plague run'])};"
          f" camp within 5 yd of a trap on it {st.mean(X['camp members within 5 yd of a trap on the camp']):.1f}; neighbours in 12.5 yd {st.mean(X['12.5 yd neighbours']):.1f};"
          f" old trap <7 yd of his place {m['old trap by his place']/m['sec']:.1%}, of the pile {m['old trap by the pile']/m['sec']:.1%}")
    return rec, runs, per

def T(*k): return [M[i-1] for i in k]
if __name__ == "__main__":
    report(TODAY)
    report(Layout("today's stops, no slides", T(1,2,3,4,5,6,6,7,8,9)))
    report(Layout("skip M1 only", T(2,2,3,4,5,6,6,7,8,9)))
    for sp in (1.1, 1.8, 2.4):
        for stay in (False, True):
            report(Layout(f"hubs M2 M4 M6 M9, spacing {sp} stay {stay}", T(2,2,4,4,4,6,6,6,9,9), spacing=sp, stay=stay))
