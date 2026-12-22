"""Sinh 50 test cho MAP vao tests/subK/NN.inp. Chay: python3 -I gen_tests.py <thu muc ra>

Sub1 01-12 (M, N <= 10), sub2 13-25 (M = 1), sub3 26-37 (10 < M, N <= 50), sub4 38-50. 01 va 13 la vi du.
Moi test (tru vi du) co toi 10 testcase, tron nhieu kieu: ngau nhien bang chu nho, cay mot hinh chu nhat chung o
hai vi tri khac nhau (goc doi dien, dai va det, cao va hep), nhieu hinh cay canh tranh dien tich, bang toan 'a',
bang tuan hoan lech pha, bang gan giong nhau bi sua vai o, hai bang khong co ky tu chung (dap an 0). Seed co dinh."""
import random, sys, os
OUT = sys.argv[1]; rng = random.Random(20261223)
AL = "abcdefghijklmnopqrstuvwxyz"
idx = 0
def w(sub, cases):
    global idx; idx += 1
    assert 1 <= len(cases) <= 10
    for a, b in cases:
        m, n = len(a), len(a[0]); assert len(b) == m and 1 <= m <= 100 and 1 <= n <= 100
        assert all(len(r) == n and r.islower() and r.isalpha() for r in a + b)
        assert sub != 1 or max(m, n) <= 10
        assert sub != 2 or m == 1
        assert sub != 3 or (10 < m <= 50 and 10 < n <= 50)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, f"{idx:02d}.inp"), "w") as f:
        f.write(f"{len(cases)}\n" + "".join(f"{len(a)} {len(a[0])}\n" + "\n".join(a + b) + "\n" for a, b in cases))
def grid(m, n, al): return [[rng.choice(al) for _ in range(n)] for _ in range(m)]
def out(a, b): return ["".join(r) for r in a], ["".join(r) for r in b]
def rand(m, n, c): return out(grid(m, n, AL[:c]), grid(m, n, AL[:c]))
def paste(a, b, h, wd, pa, pb, al):
    p = grid(h, wd, al)
    for i in range(h):
        for j in range(wd): a[pa[0] + i][pa[1] + j] = p[i][j]; b[pb[0] + i][pb[1] + j] = p[i][j]
def plant(m, n, h, wd, c=26, corner=None):
    """Mot hinh h x wd chung. corner: 0..3 = goc trong A, goc doi dien trong B; None = vi tri ngau nhien."""
    a, b = grid(m, n, AL[:c]), grid(m, n, AL[:c])
    if corner is None: pa, pb = [(rng.randint(0, m - h), rng.randint(0, n - wd)) for _ in range(2)]
    else:
        pa = ((m - h) * (corner & 1), (n - wd) * (corner >> 1)); pb = (m - h - pa[0], n - wd - pa[1])
    paste(a, b, h, wd, pa, pb, AL[:c]); return out(a, b)
def rival(m, n, c=4):
    """Nhieu hinh cay hinh dang khac nhau, dien tich gan nhau: dai det, cao hep, gan vuong."""
    a, b = grid(m, n, AL[:c]), grid(m, n, AL[13:13 + c]); al = AL[:c]
    S = max(2, m * n // 6)
    for h in rng.sample(range(1, m + 1), min(m, 4)):
        wd = max(1, min(n, S // h + rng.randint(-1, 1)))
        paste(a, b, h, wd, (rng.randint(0, m - h), rng.randint(0, n - wd)), (rng.randint(0, m - h), rng.randint(0, n - wd)), al)
    return out(a, b)
def full(m, n, ch="a", noise=0):
    a = [[ch] * n for _ in range(m)]; b = [[ch] * n for _ in range(m)]
    for g in (a, b):
        for _ in range(noise): g[rng.randrange(m)][rng.randrange(n)] = "b"
    return out(a, b)
def periodic(m, n, p, q, c=3):
    t = grid(p, q, AL[:c]); s, r = rng.randrange(p), rng.randrange(q)
    a = [[t[i % p][j % q] for j in range(n)] for i in range(m)]
    b = [[t[(i + s) % p][(j + r) % q] for j in range(n)] for i in range(m)]
    for g in (a, b):
        for _ in range(max(1, m * n // 400)): g[rng.randrange(m)][rng.randrange(n)] = "z"
    return out(a, b)
def similar(m, n, c, flips):
    """B la A xe dich vong va sua vai o."""
    a = grid(m, n, AL[:c]); s, r = rng.randrange(m), rng.randrange(n)
    b = [[a[(i + s) % m][(j + r) % n] for j in range(n)] for i in range(m)]
    for _ in range(flips): b[rng.randrange(m)][rng.randrange(n)] = rng.choice(AL[:c])
    return out(a, b)
def disjoint(m, n): return out(grid(m, n, AL[:13]), grid(m, n, AL[13:]))
def mix(M, N, lo=1, k=10):
    """k testcase tron kieu, kich thuoc trong [lo, M] x [lo, N] (nua so testcase dung co toi da)."""
    r = []
    for t in range(k):
        m, n = (M, N) if t % 2 == 0 else (rng.randint(lo, M), rng.randint(lo, N))
        kind = rng.randrange(8); h, wd = rng.randint(1, m), rng.randint(1, n)
        r.append([lambda: rand(m, n, rng.choice([1, 2, 3, 26])), lambda: plant(m, n, h, wd, rng.choice([3, 26])),
                  lambda: plant(m, n, h, wd, 26, rng.randrange(4)), lambda: rival(m, n), lambda: full(m, n, "a", rng.randint(0, 4)),
                  lambda: periodic(m, n, rng.randint(1, min(m, 5)), rng.randint(1, min(n, 5))), lambda: similar(m, n, rng.choice([2, 4, 26]), rng.randint(0, 6)),
                  lambda: disjoint(m, n)][kind]())
    return r
# sub1
w(1, [(["banana", "orange", "applep", "grapes", "cherry"], ["pqpqpq", "wxange", "wxplep", "wxapes", "zzzzzz"])])
w(1, [(["a"], ["a"]), (["a"], ["b"]), rand(1, 10, 2), rand(10, 1, 2), full(10, 10), disjoint(10, 10)])
w(1, [rand(10, 10, c) for c in (1, 2, 2, 3, 3, 4, 5, 8, 26, 26)])
w(1, [plant(10, 10, h, wd, 26, c) for h, wd, c in ((3, 4, 0), (4, 3, 1), (1, 9, 2), (9, 1, 3), (5, 5, 0), (2, 7, 1), (7, 2, 2), (6, 3, 3), (3, 6, 0), (8, 8, 2))])
w(1, [rival(10, 10) for _ in range(10)])
w(1, [periodic(10, 10, rng.randint(1, 4), rng.randint(1, 4)) for _ in range(10)])
w(1, [similar(10, 10, 3, f) for f in range(10)])
for _ in range(5): w(1, mix(10, 10))
# sub2: M = 1
w(2, [(["acbcb"], ["cacbc"])])
w(2, [rand(1, 100, c) for c in (1, 2, 2, 2, 3, 3, 4, 5, 10, 26)])
w(2, [plant(1, 100, 1, x, 26, c) for x, c in ((50, 0), (30, 2), (99, 0), (10, 2), (60, 2), (45, 0), (1, 0), (80, 2), (20, 0), (70, 2))])
w(2, [full(1, 100, "a", f) for f in range(10)])
w(2, [periodic(1, 100, 1, q, 2) for q in range(1, 11)])
w(2, [similar(1, 100, 2, f) for f in range(10)])
w(2, [disjoint(1, 100), full(1, 100), (["a"], ["a"]), (["a"], ["b"]), rand(1, 2, 2), rand(1, 3, 2)])
w(2, [rival(1, 100) for _ in range(10)])
for _ in range(5): w(2, mix(1, 100))
# sub3
w(3, [plant(50, 50, h, wd, 26, c) for h, wd, c in ((20, 20, 0), (1, 49, 1), (49, 1, 2), (30, 10, 3), (10, 30, 0), (5, 48, 1), (48, 5, 2), (25, 26, 3), (33, 7, 1), (7, 33, 2))])
w(3, [rand(50, 50, c) for c in (1, 2, 2, 2, 3, 3, 4, 5, 10, 26)])
w(3, [rival(50, 50) for _ in range(10)])
w(3, [periodic(50, 50, rng.randint(1, 7), rng.randint(1, 7), 2) for _ in range(10)])
w(3, [similar(50, 50, 2, 3 * f) for f in range(10)])
w(3, [full(50, 50, "a", 3 * f) for f in range(10)])
w(3, [plant(11, 50, 11, 20, 2), plant(50, 11, 20, 11, 2), plant(11, 11, 4, 9, 2), disjoint(50, 50), rival(11, 50), rival(50, 11)])
for _ in range(5): w(3, mix(50, 50, 11))
# sub4
w(4, [plant(100, 100, h, wd, 26, c) for h, wd, c in ((40, 40, 0), (1, 100, 1), (100, 1, 2), (60, 20, 3), (20, 60, 0), (5, 97, 1), (97, 5, 2), (50, 51, 3), (70, 13, 1), (13, 70, 2))])
w(4, [rand(100, 100, c) for c in (1, 2, 2, 2, 3, 3, 4, 5, 10, 26)])
w(4, [full(100, 100, "a", 4 * f) for f in range(10)])
w(4, [rival(100, 100) for _ in range(10)])
w(4, [periodic(100, 100, rng.randint(1, 9), rng.randint(1, 9), 2) for _ in range(10)])
w(4, [similar(100, 100, 2, 5 * f) for f in range(10)])
w(4, [plant(100, 100, rng.randint(2, 30), rng.randint(2, 30), 2) for _ in range(10)])
w(4, [rival(100, 100, 2) for _ in range(5)] + [similar(100, 100, 26, 40) for _ in range(5)])
w(4, [plant(100, rng.randint(1, 5), 50, 1, 2) for _ in range(3)] + [rand(1, 100, 2), rand(100, 1, 2)] + [full(100, 100, "a", 200) for _ in range(5)])
for _ in range(4): w(4, mix(100, 100))
assert idx == 50, idx
print("50 test")
