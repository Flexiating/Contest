"""Sinh 50 test: python3 gen_tests.py tests. Sau do chay loi giai chinh de co file .out."""
import random, sys, pathlib
OUT = pathlib.Path(sys.argv[1]); random.seed(2026122502); pos = 0
LIM = [(1, 2000), (3, 3), (10, 10), (50, 50), (150, 150), (2000, 2000)]
def emit(sub, g):
    global pos; pos += 1; n, m = len(g), len(g[0])
    assert 1 <= n <= LIM[sub - 1][0] and 1 <= m <= LIM[sub - 1][1] and all(len(r) == m for r in g)
    s = f"{n} {m}\n" + "".join((r if isinstance(r, str) else r.decode()) + "\n" for r in g); assert set(s) <= set("0123456789 \n") and len(s) <= 4194304
    d = OUT / f"sub{sub}"; d.mkdir(parents=True, exist_ok=True); (d / f"{pos:02d}.inp").write_text(s)
def full(n, m, c): return [bytearray(c.encode() * m) for _ in range(n)]
def rnd(n, m, p): return ["".join(random.choices("10", (p, 1 - p), k=m)) for _ in range(n)]
def few(n, m, k):                               # chi k o cam
    g = full(n, m, "0")
    for _ in range(k): g[random.randrange(n)][random.randrange(m)] = 49
    return g
def zero(g, r, c, h, w):
    for i in range(r, r + h): g[i][c:c + w] = b"0" * w
def stair(n, m, steps, flip=False):
    """Bac thang: hang i co w(i) o trong, giam dan theo duong cong, nen moi chieu cao cho mot be ngang khac nhau."""
    g = full(n, m, "1"); q = sorted(random.sample(range(1, n), min(steps, n - 1))) + [n]; prev = 0
    for h in q:
        w = max(1, min(m, round(m * (n - prev) / n * (.35 + .65 * (n - prev) / n)))); zero(g, prev, 0, h - prev, w); prev = h
    if flip: g = [r[::-1] for r in g[::-1]]
    return g
def hyper(n, m, k, noise=0):
    """Cac khoi trong roi nhau, khoi cao thi hep, khoi rong thi thap; khoi dien tich lon nhat khong bao trum khoi khac."""
    g = full(n, m, "1"); r = c = 0
    for i in range(k):
        f = (i + 1) / (k + 1); h = max(1, int(n * f / 1.6)); w = max(1, int(m * (1 - f) / 1.6))
        if random.random() < .8: h = max(1, h - random.randint(0, max(1, n // 40))); w = max(1, w - random.randint(0, max(1, m // 40)))
        rr, cc = random.choice([(0, i * m // (3 * k)), (n - h, m - w), (0, m - w), (n - h, 0)]) if i % 2 else (random.randint(0, n - h), random.randint(0, m - w))
        zero(g, rr, min(cc, m - w), h, w)
    for _ in range(noise): g[random.randrange(n)][random.randrange(m)] = 49
    return g
def cross(n, m, a, b):                          # mot dai ngang cao a, mot dai doc rong b
    g = full(n, m, "1"); zero(g, random.randint(0, n - a), 0, a, m); zero(g, 0, random.randint(0, m - b), n, b); return g
def two(n, m, h1, w1, h2, w2):                  # hai khoi roi nhau o hai goc
    g = full(n, m, "1"); zero(g, 0, 0, h1, w1); zero(g, n - h2, m - w2, h2, w2); return g
def runs(m, k):                                 # mot hang, k doan trong
    s = "".join("0" * random.randint(1, 2 * m // k) + "1" * random.randint(1, 3) for _ in range(k)); return [(s + "1" * m)[:m]]

emit(1, ["0010001"]); emit(1, ["0"]); emit(1, ["1"]); emit(1, ["0" * 2000]); emit(1, ["1" * 2000]); emit(1, ["01" * 1000])
emit(1, runs(2000, 40)); emit(1, ["0" * 999 + "1" + "0" * 1000]); emit(1, runs(1999, 4)); emit(1, rnd(1, 2000, .2))
emit(2, ["00", "00"]); emit(2, full(3, 3, "0")); emit(2, full(3, 3, "1")); emit(2, ["000", "010", "000"]); emit(2, ["001", "001", "110"]); emit(2, ["0", "0", "0"]); emit(2, ["100", "000"])
emit(3, ["1100", "0110"]); emit(3, full(10, 10, "0")); emit(3, two(10, 10, 2, 8, 7, 2)); emit(3, stair(10, 10, 9)); emit(3, rnd(10, 10, .15)); emit(3, few(10, 9, 3)); emit(3, cross(9, 10, 2, 3))
emit(4, two(50, 50, 5, 48, 44, 2)); emit(4, full(50, 50, "0")); emit(4, stair(50, 50, 40)); emit(4, hyper(50, 50, 6)); emit(4, few(50, 50, 6)); emit(4, cross(50, 49, 3, 6)); emit(4, rnd(50, 50, .08)); emit(4, stair(37, 50, 20, True))
emit(5, two(150, 150, 12, 149, 137, 14)); emit(5, full(150, 150, "0")); emit(5, stair(150, 150, 140)); emit(5, hyper(150, 150, 9, 5)); emit(5, few(150, 150, 12)); emit(5, stair(149, 150, 70, True)); emit(5, rnd(150, 150, .02)); emit(5, cross(150, 150, 20, 11))
emit(6, two(2000, 2000, 100, 1990, 1899, 90)); emit(6, full(2000, 2000, "0")); emit(6, stair(2000, 2000, 1900)); emit(6, hyper(2000, 2000, 14, 20)); emit(6, few(2000, 2000, 60))
emit(6, stair(2000, 1999, 600, True)); emit(6, rnd(2000, 2000, .001)); emit(6, cross(2000, 2000, 300, 170)); emit(6, few(1999, 2000, 3)); emit(6, few(2000, 2000, 1500))
assert pos == 50
