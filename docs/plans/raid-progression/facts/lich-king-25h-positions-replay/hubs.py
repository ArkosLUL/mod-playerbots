"""Shortest chain of camp places for the ten rows, within bounds on yards to him and to the pile."""
import math
from traps import d, O, M, I, pol, C
ROW_O = [1,2,3,4,5,6,7,8,9,9]; ROW_I = [1,1,2,3,4,5,6,7,9,10]
SH = [pol(a, 41) for a in (43, 137, 223, 317)]
def seg(p, a, b):
    vx, vy = b[0]-a[0], b[1]-a[1]; L = vx*vx+vy*vy; u = max(0, min(1, ((p[0]-a[0])*vx+(p[1]-a[1])*vy)/L)) if L else 0
    return math.hypot(a[0]+u*vx-p[0], a[1]+u*vy-p[1])
def ok(q, r, lo, hi, plo, phi):
    o, i = O[ROW_O[r]-1], I[ROW_I[r]-1]
    return lo <= d(q, o) <= hi and plo <= d(q, i) <= phi and all(seg(s, q, o) > 6 and d(s, q) > 8 for s in SH)
def chain(cands, lo, hi, plo, phi, fixed_end=M[8], start=M[1], movecost=3.0, phi_rows=None):
    best = {}
    for r in range(10):
        now = {}
        for n, q in cands.items():
            if r == 9 and n != "M9": continue
            if not ok(q, r, lo, hi, plo, phi): continue
            if r == 0: now[n] = (d(start, q), [n]); continue
            opts = [(c + d(cands[m], q) + (movecost if m != n else 0), path+[n]) for m, (c, path) in best.items()]
            if opts: now[n] = min(opts)
        best = now
        if not best: return None, r
    return min(best.values())
if __name__ == "__main__":
    stops = {f"M{i+1}": m for i, m in enumerate(M)}
    for lo, hi, plo, phi in ((8,24,10,24),(8,28,10,28),(8,30,10,32),(12,28,12,28),(14,30,12,30)):
        print("stops only", (lo,hi,plo,phi), chain(stops, lo, hi, plo, phi))
    grid = {f"{a},{r}": pol(a, r) for a in range(0, 360, 5) for r in range(4, 37, 2)}; grid["M9"] = M[8]
    for lo, hi, plo, phi in ((12,28,12,26),(14,28,14,28),(14,30,14,30),(16,28,16,28)):
        print("grid", (lo,hi,plo,phi), chain(grid, lo, hi, plo, phi))
