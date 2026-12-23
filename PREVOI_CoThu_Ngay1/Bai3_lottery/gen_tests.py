"""Sinh 50 test cho LOTTERY vào tests/subK/NN.inp. Chạy: python3 -I gen_tests.py <thư mục ra>

Sub1 01-12 (N <= 10), sub2 13-24 (rừng), sub3 25-37 (mỗi đỉnh thuộc không quá một chu trình), sub4 38-50 (xương rồng bất kỳ).
01, 02 là ví dụ. Dáng: đường thẳng, sao, sâu róm, chổi, nhị phân, ngẫu nhiên; một chu trình dài, chu trình có đuôi dài,
chuỗi tam giác (số đường đi ~2^2000, bắt lỗi quên lấy dư và liệt kê), hoa (mọi chu trình chung một đỉnh), chu trình lồng cây,
đồ thị không liên thông, M = 0. Nhãn đỉnh và thứ tự cạnh được xáo. Seed cố định."""
import random, sys, os
OUT = sys.argv[1]; rng = random.Random(20261225); idx = 0; N = 4000
def w(sub, n, E, shuf=True):
    global idx; idx += 1
    assert 1 <= n <= N and len({frozenset(e) for e in E}) == len(E) <= 10 ** 5 and all(u != v and 1 <= u <= n and 1 <= v <= n for u, v in E)
    assert sub != 1 or n <= 10
    if shuf:
        q = list(range(1, n + 1)); rng.shuffle(q); E = [(q[u - 1], q[v - 1]) if rng.random() < .5 else (q[v - 1], q[u - 1]) for u, v in E]; rng.shuffle(E)
    if sub == 2:
        p = list(range(n + 1))
        def fd(x):
            while p[x] != x: p[x] = p[p[x]]; x = p[x]
            return x
        for u, v in E: assert fd(u) != fd(v); p[fd(u)] = fd(v)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    open(os.path.join(d, f"{idx:02d}.inp"), "w").write(f"{n} {len(E)}\n" + "".join(f"{u} {v}\n" for u, v in E))
class C:
    """Dựng xương rồng bằng cách gắn dần cầu và chu trình."""
    def __init__(s): s.n = 1; s.E = []; s.cyc = set()
    def edge(s, u): s.n += 1; s.E.append((u, s.n)); return s.n
    def cycle(s, u, k):
        """Gắn chu trình k đỉnh qua u, trả về các đỉnh mới."""
        new = list(range(s.n + 1, s.n + k)); s.n += k - 1; p = [u] + new; s.E += list(zip(p, p[1:])) + [(p[-1], u)]; s.cyc |= set(p); return new
    def path(s, u, k):
        for _ in range(k): u = s.edge(u)
        return u
def tree(n, par): return n, [(par(i), i) for i in range(2, n + 1)]
line = lambda n: tree(n, lambda i: i - 1)
star = lambda n: tree(n, lambda i: 1)
rand = lambda n: tree(n, lambda i: rng.randint(1, i - 1))
near = lambda n, k: tree(n, lambda i: rng.randint(max(1, i - k), i - 1))
cater = lambda n: tree(n, lambda i: i - 1 if i <= n // 2 else i - n // 2)
broom = lambda n: tree(n, lambda i: i - 1 if i <= n // 2 else n // 2)
binary = lambda n: tree(n, lambda i: i // 2)
legs = lambda n, c: tree(n, lambda i: 1 if i <= c + 1 else i - c)
def cactus(n, one, ks, pc, recent=0):
    """one: mỗi đỉnh thuộc nhiều nhất một chu trình. ks: hàm chọn độ dài. pc: xác suất gắn chu trình. recent: chỉ gắn vào các đỉnh gần đây."""
    c = C()
    while c.n < n:
        u = rng.randint(max(1, c.n - recent) if recent else 1, c.n); k = ks()
        if rng.random() < pc and c.n + k - 1 <= n:
            if one and u in c.cyc: u = c.edge(u)
            if c.n + k - 1 <= n: c.cycle(u, k); continue
        if c.n < n: c.edge(u)
    return c.n, c.E
def join(*gs):
    n = 0; E = []
    for m, e in gs: E += [(u + n, v + n) for u, v in e]; n += m
    return n, E
def ring(n): c = C(); c.cycle(1, n); return c.n, c.E
def chain(n, k, bridge):
    """Chuỗi chu trình độ dài k; bridge: nối nhau bằng cầu (mỗi đỉnh một chu trình)."""
    c = C(); u = 1
    while c.n + k - 1 + bridge <= n:
        v = c.cycle(u, k); u = v[len(v) // 2] if k > 3 else v[0]
        if bridge: u = c.edge(u)
    c.path(u, n - c.n); return c.n, c.E
def sun(k, t):
    c = C(); vs = [1] + c.cycle(1, k)
    for v in vs: c.path(v, t)
    return c.n, c.E
def flower(n, k):
    c = C()
    while c.n + k - 1 <= n: c.cycle(1, k)
    c.path(1, n - c.n); return c.n, c.E
def fractal(n, k):
    """Mỗi đỉnh của chu trình lại mang một chu trình, theo chiều rộng."""
    c = C(); q = [1]
    for u in q:
        if c.n + k - 1 > n: break
        q += c.cycle(u, k)
    c.path(c.n, n - c.n); return c.n, c.E
w(1, 3, [(1, 2), (2, 3)], False); w(1, 3, [(1, 3), (2, 3), (1, 2)], False); w(1, 1, []); w(1, 10, []); w(1, *ring(10)); w(1, *chain(9, 3, 0)); w(1, *flower(10, 4)); w(1, *line(10))
w(1, *fractal(9, 3)); w(1, *cactus(10, False, lambda: 3, .8)); w(1, *join(ring(4), flower(5, 3), (1, []))); w(1, *cactus(10, False, lambda: rng.randint(3, 5), .7))
w(2, N, []); w(2, *line(N)); w(2, *star(N)); w(2, *rand(N)); w(2, *near(N, 5)); w(2, *cater(N)); w(2, *broom(N)); w(2, *binary(N)); w(2, *legs(N, 60)); w(2, *legs(N, 3)); w(2, *join(*[rand(400) for _ in range(9)], (400, []))); w(2, *near(N, 100))
w(3, *ring(N)); w(3, *sun(1000, 3)); w(3, *sun(4, 999)); w(3, *sun(63, 62)); w(3, *chain(N, 3, 1)); w(3, *chain(N, 4, 1)); w(3, *chain(N, 101, 1)); w(3, *cactus(N, True, lambda: 3, .9)); w(3, *cactus(N, True, lambda: rng.randint(3, 60), .8, 40))
w(3, *cactus(N, True, lambda: rng.randint(3, 12), .8)); w(3, *join(ring(1333), chain(1333, 5, 1), sun(31, 42), (1, []))); w(3, *cactus(N, True, lambda: 3, .9, 4)); w(3, *join(ring(2000), ring(1999)))
w(4, *chain(N, 3, 0)); w(4, *chain(N, 4, 0)); w(4, *flower(N, 3)); w(4, *flower(N, 64)); w(4, *flower(N, 1334)); w(4, *fractal(N, 3)); w(4, *fractal(N, 64)); w(4, *cactus(N, False, lambda: 3, 1)); w(4, *cactus(N, False, lambda: 3, 1, 5))
w(4, *cactus(N, False, lambda: rng.randint(3, 80), .9, 100)); w(4, *cactus(N, False, lambda: rng.choice([3, 4, 5, 400]), .8)); w(4, *join(chain(1500, 3, 0), fractal(1500, 5), flower(999, 7), (1, []))); w(4, *chain(N, 50, 0))
assert idx == 50
