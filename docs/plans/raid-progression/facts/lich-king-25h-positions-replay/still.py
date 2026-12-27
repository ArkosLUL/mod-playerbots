"""What the walk keeps the melee clear of: old traps on their spots today, and had he stood still with the
melee at the same offsets from him and every trap aimed at them landing at its offset."""
import collections, statistics as st, bisect
from sim import US, d
a = collections.Counter(); per = []; livecount = []
for U in US:
    p = U.p; c = collections.Counter()
    mel = [g for g, r in p["roles"].items() if r in ("melee", "tank")]
    tr = []
    for tv, tc, who, spot, end in U.traps:
        h = U.at(U.him, tc)
        rel = (spot[0]-h[1], spot[1]-h[2]) if h else None
        tr.append((tv, end, spot, rel, who in mel))
    for t in range(20000, U.stop, 1000):
        h = U.at(U.him, t)
        if not h: continue
        close = sum(1 for tv, end, s, rel, m in tr if tv+5000 < t < tv+60000 and m and rel and d(rel, (0, 0)) < 14)
        c["live"] += close; c["t"] += 1; c["him"] += any(tv+5000 < t < tv+60000 and m and d(rel, (0,0)) < 5 for tv, end, s, rel, m in tr if rel)
        for g in mel:
            r = U.at(g, t)
            if not r or r[5] <= 0 or d(r[1:3], h[1:3]) > 14: continue
            q = r[1:3]; o = (q[0]-h[1], q[1]-h[2])
            c["n"] += 1
            c["today"] += any(tv+5000 < t < end and d(s, q) < 5 for tv, end, s, rel, m in tr)
            c["still"] += any(tv+5000 < t < tv+60000 and m and rel and d(rel, o) < 5 for tv, end, s, rel, m in tr)
    per.append((c["today"]/c["n"], c["still"]/c["n"], c["live"]/c["t"], c["him"]/c["t"]))
for i, n in enumerate(("melee and tank samples within 5 yd of an armed trap today", "the same had he stood still", "armed traps within 14 yd of him had he stood still", "a trap within 5 yd of his own spot had he stood still")):
    v = [x[i] for x in per]; print(n, f"{st.median(v):.2f} ({min(v):.2f}-{max(v):.2f})")
yd = []
for U in US:
    tot = 0; last = None
    for t in range(0, U.stop, 1000):
        r = U.at(U.him, t)
        if r and last and d(r[1:3], last) > .5: tot += d(r[1:3], last)
        if r: last = r[1:3]
    yd.append(tot)
print("he walked yd", st.median(yd), min(yd), max(yd))
