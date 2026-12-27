from score import *
import sim
from sim import run, US
def expo(U, o):
    """member-seconds of the camp within 10 yd of an armed trap, and most members at once"""
    s = 0; top = 0
    for i in range(0, U.stop//500):
        t = i*500; n = 0
        lv = [z for tv, z, who in o["traps"] if tv+5000 < t < tv+60000]
        if not lv: continue
        for g, tr in o["track"].items():
            if i < len(tr) and any(d(tr[i][1], z) < 10 for z in lv): n += 1
        s += n*.5; top = max(top, n)
    return s, top
def early(U, L, o):
    """seconds in 0-20 s with him out of a caster's 33.5 yd, a ranged bot; nearest he came to the camp"""
    far = n = 0; near = 99
    for g in U.camp:
        if U.p["roles"][g] != "ranged": continue
        reach = 38.5 if U.p["classes"][g] == 3 else 33.5; n += 1
        for t, q, w in o["track"][g]:
            if t < 20000:
                h = U.at(U.him, t)
                if h: far += .5*(d(q, h[1:3]) > reach); near = min(near, d(q, h[1:3]))
    return far/n, near
def go(L):
    if L.engage != M[1]:
        keep = [dict(s[1]) for U in US for s in U.p["snaps"][:0]]
        old = Pull.at
        def at(self, g, t, _o=old):
            r = _o(self, g, t)
            if r and t <= 1500 and g in self.camp:
                k = spiral(self.camp.index(g), L.spacing); r = [r[0], L.engage[0]+k[0], L.engage[1]+k[1]]+list(r[3:])
            return r
        Pull.at = at
    try: rec, runs, per = report(L)
    finally:
        if L.engage != M[1]: Pull.at = old
    e = [expo(U, o) for U, o in zip(US, runs)]; f = [early(U, L, o) for U, o in zip(US, runs)]
    print(f"    camp member-s within 10 yd of an armed trap a pull {st.median([x[0] for x in e]):.0f}, most at once {st.median([x[1] for x in e]):.0f}; first 20 s: ranged s out of his reach {st.median([x[0] for x in f]):.1f} (max {max(x[0] for x in f):.1f}), nearest he came {st.median([x[1] for x in f]):.0f}")
    return rec, runs
if __name__ == "__main__":
    a, ra = go(Layout("today's stops, slides simulated", T(1,2,3,4,5,6,6,7,8,9), slide=True))
    best = {}
    for n, L in {
        "today, camp does not slide": Layout("today's stops, no camp slides", T(1,2,3,4,5,6,6,7,8,9)),
        "M2 M2, no slides": Layout("M2 M2 M3, no slides", T(2,2,3,4,5,6,6,7,8,9)),
        "M2 M3 M3, no slides": Layout("M2 M3 M3, no slides", T(2,3,3,4,5,6,6,7,8,9)),
        "engage M2 then M3": Layout("engage M2, M3 M3 M3, no slides", T(3,3,3,4,5,6,6,7,8,9)),
        "engage M3": Layout("engage M3, M3 M3 M3, no slides", T(3,3,3,4,5,6,6,7,8,9), engage=M[2]),
        "engage M3 slides": Layout("engage M3, M3 M3 M3, slides", T(3,3,3,4,5,6,6,7,8,9), engage=M[2], slide=True),
        "engage M3 stay": Layout("engage M3, M3 M3 M3, no slides, stay put after a dodge", T(3,3,3,4,5,6,6,7,8,9), engage=M[2], stay=True),
        "engage M3 1.5 stay": Layout("the same, seats 1.5", T(3,3,3,4,5,6,6,7,8,9), engage=M[2], stay=True, spacing=1.5),
        "engage M3 hubs": Layout("engage M3, 3 3 3 5 5 6 6 7 8 9, stay", T(3,3,3,5,5,6,6,7,8,9), engage=M[2], stay=True)}.items():
        best[n] = go(L)[0]
        for r in CAMP:
            g = [x-y for x, y in zip(a[r,"s"], best[n][r,"s"])]
            by = collections.defaultdict(list)
            print(f"      {r} saved s a bot median {st.median(g):.1f} ({min(g):.1f} to {max(g):.1f}), worse in {sum(x<0 for x in g)} of {len(g)}")
