"""Sinh 50 test cho DISTANCE vao tests/subK/NN.inp. Chay: python3 -I gen_tests.py <thu muc ra>

Sub1 01-10 (N, T <= 300), sub2 11-20 (300 < N, T <= 2000), sub3 21-32 (khong co U), sub4 33-50. 01 la vi du.
May cham cua trang nhan moi file toi da 4 MB, nen N = 2*10^5, T = 10^5 va toa do 10 chu so khong cung xuat hien
trong mot test: test N lon dung toa do nho va vai diem +-10^9; test toa do lon dung N, T nho hon.
Kieu diem: ngau nhien, tren duong cheo (x+y hoac x-y khong doi), vai diem cuc tri bi U doi lien tuc, chu thap.
Truy van: rong (bat O(N) moi truy van), ngan, L = R, quanh diem vua doi. Seed co dinh."""
import random, sys, os
OUT = sys.argv[1]; rng = random.Random(20261224); G = 10 ** 9
idx = 0
def w(sub, pts, ops):
    global idx; idx += 1; n = len(pts); t = len(ops)
    assert 1 <= n <= 200000 and 1 <= t <= 100000 and all(abs(x) <= G and abs(y) <= G for x, y in pts)
    for o in ops:
        if o[0] == "Q": assert 0 <= o[1] <= o[2] < n
        else: assert 0 <= o[1] < n and abs(o[2]) <= G and abs(o[3]) <= G
    assert any(o[0] == "Q" for o in ops)
    assert sub != 1 or max(n, t) <= 300
    assert sub != 2 or (300 < n <= 2000 and 300 < t <= 2000)
    assert sub != 3 or all(o[0] == "Q" for o in ops)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True); p = os.path.join(d, f"{idx:02d}.inp")
    with open(p, "w") as f:
        f.write(f"{n}\n" + "".join(f"{x} {y}\n" for x, y in pts) + f"{t}\n" + "".join(" ".join(map(str, o)) + "\n" for o in ops))
    assert os.path.getsize(p) <= 4194304, (idx, os.path.getsize(p))
def one(kind, X):
    r = lambda: rng.randint(-X, X)
    if kind == "rand": return r(), r()
    if kind == "sum": x = r(); return x, max(-X, min(X, -x + rng.randint(-2, 2)))      # x + y gan nhu khong doi
    if kind == "dif": x = r(); return x, max(-X, min(X, x + rng.randint(-2, 2)))       # x - y gan nhu khong doi
    if kind == "cross": return (r(), 0) if rng.random() < .5 else (0, r())
    if kind == "corner": return rng.choice([-X, X]), rng.choice([-X, X])
    if kind == "pos": return rng.randint(X - X // 10, X), rng.randint(X - X // 10, X)
def pts(n, kind, X, ext=0):
    """n diem kieu kind trong [-X, X]; ext diem duoc thay bang goc +-10^9."""
    p = [one(kind, X) for _ in range(n)]
    for i in rng.sample(range(n), min(n, ext)): p[i] = one("corner", G)
    return p
def q(n, kind):
    if kind == "wide": return ("Q", rng.randint(0, n // 20), n - 1 - rng.randint(0, n // 20))
    if kind == "short": l = rng.randrange(n); return ("Q", l, min(n - 1, l + rng.randint(0, 20)))
    if kind == "point": l = rng.randrange(n); return ("Q", l, l)
    l, r = sorted((rng.randrange(n), rng.randrange(n))); return ("Q", l, r)
def ops(n, t, pu, kind, X, qk=("any", "wide", "short", "point"), hot=None):
    """t thao tac, ty le U la pu; hot: so diem 'nong' bi doi lien tuc, luan phien cuc tri va binh thuong."""
    H = rng.sample(range(n), min(n, hot)) if hot else None; r = []
    for _ in range(t):
        if rng.random() < pu:
            i = rng.choice(H) if H else rng.randrange(n)
            x, y = one("corner", G) if H and rng.random() < .3 else one(kind, X)
            r.append(("U", i, x, y))
        elif H and rng.random() < .5:
            i = rng.choice(H); l = rng.randint(0, i); r.append(("Q", l, rng.randint(i, n - 1)))
        else: r.append(q(n, rng.choice(qk)))
    if not any(o[0] == "Q" for o in r): r[-1] = ("Q", 0, n - 1)
    return r
# sub1
w(1, [(10, 10), (10, 20), (20, 20), (20, 10)], [("U", 1, 20, 20), ("Q", 0, 3), ("Q", 1, 1)])
w(1, [(5, -7)], [("Q", 0, 0), ("U", 0, G, -G), ("Q", 0, 0)])
w(1, pts(300, "rand", G), ops(300, 300, .5, "rand", G))
w(1, pts(300, "corner", G), ops(300, 300, .3, "corner", G))
w(1, pts(300, "sum", G), ops(300, 300, .5, "sum", G))
w(1, pts(300, "dif", G), ops(300, 300, .5, "dif", G))
w(1, pts(2, "corner", G), ops(2, 300, .5, "corner", G))
w(1, pts(300, "cross", G), ops(300, 300, .4, "cross", G))
w(1, pts(300, "pos", G), ops(300, 300, .4, "pos", G))
w(1, pts(255, "rand", 3), ops(255, 299, .6, "rand", 3, hot=5))
# sub2
w(2, pts(2000, "rand", G), ops(2000, 2000, .5, "rand", G))
w(2, pts(2000, "rand", 100), ops(2000, 2000, .5, "rand", 100, hot=3))
w(2, pts(2000, "corner", G), ops(2000, 2000, .2, "corner", G, ("wide",)))
w(2, pts(2000, "sum", G), ops(2000, 2000, .5, "sum", G))
w(2, pts(2000, "dif", G), ops(2000, 2000, .5, "dif", G))
w(2, pts(2000, "cross", G), ops(2000, 2000, .3, "cross", G, ("wide", "any")))
w(2, pts(301, "rand", G), ops(301, 2000, .7, "rand", G, hot=10))
w(2, pts(2000, "pos", G), ops(2000, 301, .5, "pos", G))
w(2, pts(1999, "rand", G), ops(1999, 1999, 0, "rand", G, ("wide",)))
w(2, pts(2000, "rand", 1000), ops(2000, 2000, .5, "rand", 1000, ("short", "any"), hot=1))
# sub3: khong co U
w(3, pts(200000, "rand", 999, 3), ops(200000, 100000, 0, "rand", 1, ("wide",)))
w(3, pts(100000, "rand", G), ops(100000, 100000, 0, "rand", 1, ("wide",)))
w(3, pts(40000, "sum", G), ops(40000, 50000, 0, "rand", 1, ("wide", "any")))
w(3, pts(40000, "dif", G), ops(40000, 50000, 0, "rand", 1, ("wide", "any")))
w(3, pts(200000, "corner", 1), ops(200000, 100000, 0, "rand", 1))
w(3, pts(100000, "rand", 999), ops(100000, 50000, 0, "rand", 1, ("any", "short", "point")))
w(3, pts(1, "rand", G), ops(1, 1000, 0, "rand", 1))
w(3, pts(30000, "corner", G), ops(30000, 30000, 0, "rand", 1, ("short", "any")))
w(3, pts(65536, "rand", 9999, 5), ops(65536, 50000, 0, "rand", 1, ("wide", "any")))
w(3, pts(100, "rand", G), ops(100, 50000, 0, "rand", 1))
w(3, pts(30000, "pos", G), ops(30000, 30000, 0, "rand", 1, ("wide", "any")))
w(3, pts(65535, "cross", G), ops(65535, 50000, 0, "rand", 1, ("wide", "short")))
# sub4
w(4, pts(200000, "rand", 999, 2), ops(200000, 100000, .3, "rand", 999, ("wide",)))
w(4, pts(150000, "rand", 99), ops(150000, 60000, .4, "rand", 99, ("wide", "any"), hot=20))
w(4, pts(100000, "rand", G), ops(100000, 70000, .4, "rand", G, ("wide",)))
w(4, pts(40000, "sum", G), ops(40000, 40000, .4, "sum", G, ("wide", "any")))
w(4, pts(40000, "dif", G), ops(40000, 40000, .4, "dif", G, ("wide", "any")))
w(4, pts(50000, "rand", G), ops(50000, 50000, .5, "rand", G))
w(4, pts(200000, "rand", 50, 1), ops(200000, 100000, .5, "rand", 50, ("wide",), hot=2))
w(4, pts(30000, "corner", G), ops(30000, 30000, .5, "corner", G, ("wide", "short")))
w(4, pts(65536, "cross", G), ops(65536, 40000, .3, "cross", G, ("wide", "any")))
w(4, pts(65537, "rand", 9999), ops(65537, 60000, .4, "rand", 9999, ("wide", "any"), hot=100))
w(4, pts(1000, "rand", G), ops(1000, 40000, .8, "rand", G))
w(4, pts(1, "rand", G), ops(1, 5000, .5, "rand", G))
w(4, pts(99999, "rand", 999), ops(99999, 50000, .2, "rand", 999, ("short", "point", "any")))
w(4, pts(30000, "pos", G), ops(30000, 30000, .4, "pos", G, ("wide", "any")))
w(4, pts(40000, "rand", G), ops(40000, 40000, .5, "rand", G, ("wide",), hot=1))
w(4, pts(200000, "sum", 999), ops(200000, 100000, .3, "sum", 999, ("wide", "any")))
w(4, pts(100000, "dif", 999), ops(100000, 50000, .3, "dif", 999, ("wide", "any")))
w(4, pts(40000, "corner", G), ops(40000, 40000, .5, "rand", G, ("wide", "any"), hot=300))
assert idx == 50, idx
print("50 test")
