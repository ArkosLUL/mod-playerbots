"""Replays phase one's camp (ranged and healers) on the recorded pulls under a layout.

Kept as recorded: him, his tanks, the melee, the Shamblings, the step times, the trap times and whom each trap was aimed at.
Moved: the camp, and every trap aimed at a camp member, which lands where the layout puts that member."""
import bisect, collections, math, statistics as st, sys, pickle
from traps import P, d, O, M, I, pol, C
from decomp import changes

DT = 100
SPEED = 6.45
REACT = 400
TRIG, CLEAR, KEEP = 5.0, 6.0, 7.0
CAMP = ("ranged", "heal")
SHARDS = [pol(a, 41) for a in (43, 137, 223, 317)]
ANG = [(math.cos(2*math.pi*k/16), math.sin(2*math.pi*k/16)) for k in range(16)]

def spiral(i, s):
    a, r = math.radians(i*137.5), s*math.sqrt(i+.5)
    return (r*math.cos(a), r*math.sin(a))

def seg(p, a, b):
    vx, vy = b[0]-a[0], b[1]-a[1]; L = vx*vx+vy*vy
    u = 0 if L == 0 else max(0, min(1, ((p[0]-a[0])*vx+(p[1]-a[1])*vy)/L))
    return math.hypot(a[0]+u*vx-p[0], a[1]+u*vy-p[1])

def floor_ok(q): return d(q, C) <= 44

class Pull:
    """What a layout does not change, read once."""
    def __init__(self, p):
        self.p = p
        self.ts = [s[0] for s in p["snaps"]]
        self.camp = sorted(g for g, r in p["roles"].items() if r in CAMP)
        self.stop = p["stop"]
        self.steps = [s["t"] for s in p["steps"]]
        self.middle = changes(p)
        ent = p["entries"]
        self.him = next(g for g, e in ent.items() if e == 36597 and any(g in s[1] for s in p["snaps"][:20]))
        self.outer = [(n["t"], tuple(map(float, n["txt"].split(",")[:2]))) for n in p["notes"] if n["k"] == "lk.outer" and "," in n["txt"]]
        self.inner = [(n["t"], tuple(map(float, n["txt"].split(",")[:2]))) for n in p["notes"] if n["k"] == "lk.inner" and "," in n["txt"]]
        casts = [c for c in p["casts"] if c["sp"] == 73539]
        life = collections.defaultdict(list)
        for t, rows in p["snaps"]:
            for g in rows:
                if ent.get(g) == 39137: life[g].append(t)
        self.traps = []
        for x in p["traps"]:
            c = [c for c in casts if -5500 < c["t"] - x["t"] < 0]
            who = c[-1].get("tgt") if c else None
            self.traps.append((x["t"], c[-1]["t"]+500 if c else x["t"], who, x["spot"], life[x["trap"]][-1]))
        self.dead = {g: t for t, g in p["deaths"]}
        self.settle = []
        for t in self.steps:
            goal = self.last(self.outer, t+300)
            i = bisect.bisect_left(self.ts, t); s = t+8000
            while i < len(self.ts) and self.ts[i] < t+8000:
                r = p["snaps"][i][1].get(self.him)
                if r and d(r[1:3], goal) <= 2.5: s = self.ts[i]; break
                i += 1
            self.settle.append(s)
        self.infest = sorted({x["t"]//1500 for x in p["dmg"] if x["sp"] == 73781})
        # infest landings: first cast land times
        self.land = [c["t"]+2000 for c in p["casts"] if c["sp"] in (70541, 73779, 73780, 73781) and c["t"] < self.stop]
    @staticmethod
    def last(rows, t):
        i = bisect.bisect_right([r[0] for r in rows], t) - 1
        return rows[max(i, 0)][1]
    def row(self, t): return bisect.bisect_right(self.steps, t)
    def at(self, g, t):
        i = bisect.bisect_right(self.ts, t) - 1
        while i >= 0 and self.ts[i] > t-2000:
            r = self.p["snaps"][i][1].get(g)
            if r: return r
            i -= 1
        return None

class Layout:
    def __init__(self, name, table=None, spacing=1.1, stay=False, recorded=False, leash=9.0, engage=M[1], engage_ms=200, wait=True, lag=0, slide=False, tables=None):
        self.name, self.table, self.spacing, self.stay, self.recorded, self.leash = name, table, spacing, stay, recorded, leash
        self.engage, self.engage_ms, self.wait, self.lag, self.slide, self.tables = engage, engage_ms, wait, lag, slide, tables
    def place(self, U, t):
        if t < self.engage_ms: return self.engage
        if self.recorded: return U.last(U.middle, t)
        return self.table[min(U.row(t), len(self.table)-1)]

def slid(base, now, traps, others):
    """SlidePlace: the spot nearest `now`, up to 14 yd from the stop, 10.5 yd off traps, else 7."""
    for clear in (10.5, 7.0):
        if min((d(now, z) for z in traps), default=99) >= clear: return now
        best = None
        for r in range(0, 15, 2):
            for cx, cy in (ANG if r else ANG[:1]):
                q = (base[0]+r*cx, base[1]+r*cy); x = d(q, now)
                if best and x >= best[0] or any(d(q, z) < clear for z in traps) or not floor_ok((q[0]+4*(q[0]-C[0])/max(1, d(q, C)), q[1]+4*(q[1]-C[1])/max(1, d(q, C)))): continue
                if any(d(q, o) < 10 for o in others) or any(d(q, k) < 7.5 for k in SHARDS): continue
                best = (x, q)
        if best: return best[1]
    return now

def clear_spot(around, pos, traps, rmax=18.0, first=1.5):
    r = first
    while r <= rmax:
        best = None
        for cx, cy in ANG:
            q = (around[0]+r*cx, around[1]+r*cy)
            if not floor_ok(q) or any(d(q, z) < KEEP for z in traps): continue
            x = d(q, pos)
            if best is None or x < best[0]: best = (x, q)
        if best: return best[1]
        r += 1.5
    return None

def blocked(pos, goal, traps, leaving=None):
    for z in traps:
        a = d(z, pos)
        if a < 3.5 or z is leaving: continue
        if seg(z, pos, goal) < (TRIG if a >= TRIG else 3.5): return True
    return False

def detour(pos, goal, traps):
    best = None
    r = 2.0
    while r <= 20:
        for cx, cy in ANG:
            q = (pos[0]+r*cx, pos[1]+r*cy); cost = r+d(q, goal)
            if best and cost >= best[0]: continue
            if not floor_ok(q) or any(d(q, z) < KEEP for z in traps) or blocked(pos, q, traps) or blocked(q, goal, traps): continue
            best = (cost, q)
        r += 2
    return best and best[1]

def run(U, L):
    pos = {}; seat = {}; goal = {}; via = {}; parked = {}; ready = {}
    for i, g in enumerate(U.camp):
        r = U.at(g, 0) or U.at(g, 1500)
        pos[g] = tuple(r[1:3]) if r else L.engage
        seat[g] = spiral(i, L.spacing); parked[g] = True; goal[g] = pos[g]; via[g] = None; ready[g] = 0
    live = []; pending = list(U.traps); landed = {}; out = dict(yd=collections.Counter(), ms=collections.Counter(), walks=collections.Counter(), track={g: [] for g in U.camp}, traps=[], set_off=0, stood3=0)
    half = {g: i % 2 for i, g in enumerate(U.camp)}; stop_at = None; slide_at = None
    was = {g: False for g in U.camp}; placeat = None; since = 0; lastfix = {g: -9999 for g in U.camp}
    for t in range(0, U.stop, DT):
        for k, (tv, tc, who, spot, end) in enumerate(pending):
            if k not in landed and t >= tc and who in pos: landed[k] = pos[who]
            if tv <= t < tv+DT:
                s = landed.get(k, spot) if who in pos else spot
                live.append([tuple(s), tv, end, who]); out["traps"].append((tv, tuple(s), who))
        live = [z for z in live if z[2] > t]
        seen = [z[0] for z in live if t >= z[1]+REACT]
        place = L.place(U, t)
        if L.slide and t >= L.engage_ms:
            if stop_at != place: stop_at = slide_at = place
            slide_at = slid(place, slide_at, seen, (U.last(U.outer, t), U.last(U.inner, t)))
            place = slide_at
        if placeat is None or d(place, placeat) > 0.3: placeat, since = place, t
        row = U.row(t)
        waits = L.wait and row and U.settle[row-1] > t
        for g in U.camp:
            if g in U.dead and U.dead[g] < t: continue
            me = pos[g]
            mine = L.tables[half[g]][U.row(t)] if L.tables else place
            want = (mine[0]+seat[g][0], mine[1]+seat[g][1])
            if t < since+REACT and t > 1000: want = None
            role = U.p["roles"][g]
            near = min((d(me, z) for z in seen), default=99)
            tgt = goal[g]
            if want is not None:
                if waits and role == "heal" and d(want, me) > 2.5:
                    # stands and heals until he has settled, unless a trap is under it
                    if near >= KEEP: tgt = me
                    else: tgt = clear_spot(want, me, seen, first=0.0) if False else (clear_spot(me, want, seen) or me)
                    if near < KEEP and goal[g] != me and all(d(goal[g], z) >= CLEAR for z in seen): tgt = goal[g]
                elif L.stay and near >= CLEAR and d(me, want) <= L.leash and parked[g]:
                    tgt = me
                elif L.stay and not parked[g] and goal[g] and d(goal[g], want) <= L.leash and all(d(goal[g], z) >= CLEAR for z in seen):
                    tgt = goal[g]
                else:
                    if any(d(want, z) < CLEAR for z in seen):
                        if d(goal[g], want) <= 18 and goal[g] != want and all(d(goal[g], z) >= CLEAR for z in seen) and not (parked[g] and near < CLEAR): tgt = goal[g]
                        else: tgt = clear_spot(me if L.stay and d(me, want) <= L.leash else want, me, seen) or me
                    else: tgt = want
            goal[g] = tgt
            step_to = tgt
            fresh = [z[0] for z in live if t < z[1]+4300]
            if d(me, tgt) > 2.5 or (not parked[g] and d(me, tgt) > 1.0):
                others = [z for z in seen if not (z in fresh and d(z, me) < TRIG)]
                if blocked(me, tgt, others):
                    if via[g] is None or d(me, via[g]) <= 1.0 or t-lastfix[g] > 1000 and blocked(me, via[g], others):
                        via[g] = detour(me, tgt, others); lastfix[g] = t
                    step_to = via[g] or me
                else: via[g] = None
                x = d(me, step_to)
                if x > 0.05:
                    s = min(x, SPEED*DT/1000); pos[g] = (me[0]+(step_to[0]-me[0])*s/x, me[1]+(step_to[1]-me[1])*s/x)
                    out["yd"][g] += s; out["ms"][g] += DT
                    if not was[g]: out["walks"][g] += 1
                    was[g] = True; parked[g] = False
                else: was[g] = False
            else: was[g] = False; parked[g] = True
            for z in live:
                if t > z[1]+5000 and d(pos[g], z[0]) < 3: out["stood3"] += 1; out["set_off"] += 1; z[2] = t; break
            if t % 500 == 0: out["track"][g].append((t, pos[g], was[g]))
    return out

US = [Pull(p) for p in P]
def summary(L, pulls=US, show=True, keep=None):
    rec = collections.defaultdict(list); runs = []
    for U in pulls:
        o = run(U, L); runs.append(o)
        for role in CAMP:
            gs = [g for g in U.camp if U.p["roles"][g] == role]
            rec[role, "s"].append(sum(o["ms"][g] for g in gs)/len(gs)/1000); rec[role, "yd"].append(sum(o["yd"][g] for g in gs)/len(gs)); rec[role, "walks"].append(sum(o["walks"][g] for g in gs)/len(gs))
        rec["set off"].append(o["set_off"])
    if show:
        f = lambda v: f"{st.median(v):.1f} ({min(v):.1f}-{max(v):.1f})"
        print(f"{L.name:44}", " | ".join(f"{r} {f(rec[r,'s'])} s {f(rec[r,'yd'])} yd {st.median(rec[r,'walks']):.1f} walks" for r in CAMP), "| set off", sum(rec["set off"]))
    return rec, runs

def recorded():
    f = lambda v: f"{st.median(v):.1f} ({min(v):.1f}-{max(v):.1f})"
    out = collections.defaultdict(list)
    for p in P:
        for role in CAMP:
            gs = [g for g, r in p["roles"].items() if r == role]
            w = [w for w in p["walks"] if w["g"] in gs and w["rule"] in ("icc lich king stand", "icc lich king shadow trap")]
            out[role, "s"].append(sum(x["b"]-x["a"] for x in w)/len(gs)/1000); out[role, "yd"].append(sum(x["yd"] for x in w)/len(gs)); out[role, "walks"].append(len(w)/len(gs))
    print(f"{'recorded (stand and trap walks)':44}", " | ".join(f"{r} {f(out[r,'s'])} s {f(out[r,'yd'])} yd {st.median(out[r,'walks']):.1f} walks" for r in CAMP))
    return out

TODAY = Layout("today, replayed", recorded=True)
if __name__ == "__main__":
    recorded(); summary(TODAY)
