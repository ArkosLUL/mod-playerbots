from score import *
from hubs import chain, ok
grid = {f"{a},{r}": pol(a, r) for a in range(0, 360, 5) for r in range(4, 37, 2)}; grid["M9"] = M[8]; grid["M8"] = M[7]
def R(*k): return [M[int(x[1])-1] if isinstance(x, str) else pol(*x) for x in k]
if __name__ == "__main__":
    A = R("M2","M2",(105,20),(105,20),(45,6),(45,6),(270,6),(270,6),"M8","M9")
    B = R("M2","M2","M3","M3",(45,8),(45,8),(290,8),(290,8),"M8","M9")
    Cc = R("M2","M2",(100,16),(100,16),(60,8),(20,6),(290,8),(270,10),"M8","M9")
    for t in (A, B, Cc): print([(round(d(a, O[o-1])), round(d(a, I[i-1]))) for a, o, i in zip(t, [1,2,3,4,5,6,7,8,9,9], [1,1,2,3,4,5,6,7,9,10])])
    for n, t in (("A", A), ("B", B), ("C", Cc)):
        report(Layout(f"centre {n}, spacing 1.1", t))
        report(Layout(f"centre {n}, spacing 1.8 stay", t, spacing=1.8, stay=True))
