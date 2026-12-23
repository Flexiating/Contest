"""Sinh 50 test cho SIMULATION vào tests/subK/NN.inp. Chạy: python3 -I gen_tests.py <thư mục ra>

Sub1 01-12 (N, M <= 1000), sub2 13-24 (y = 0, N <= 5*10^4, M <= 10^5), sub3 25-36 (N <= 5*10^4, M <= 10^5),
sub4 37-50 (N <= 10^5, M <= 3*10^5). 01 là ví dụ.
Kế hoạch: dao động quanh gốc (rất nhiều lần cắt, đáp án tới 2N), ngẫu nhiên, đi chéo qua đúng gốc (tính 2 lần), trôi xa tới 5*10^7
rồi quay về, vector 0. Lệnh: sửa ở đầu mảng (dời toàn bộ phần sau), quét cả mảng, giật qua lại, đẩy con trỏ quá hai đầu,
xen kẽ C và Q để code O(N) mỗi truy vấn không kịp. Seed cố định."""
import random, sys, os
OUT = sys.argv[1]; rng = random.Random(20261224); idx = 0
LIM = {1: (1000, 1000), 2: (50000, 100000), 3: (50000, 100000), 4: (100000, 300000)}
def w(sub, plan, ops):
    global idx; idx += 1; n, m = len(plan), len(ops)
    if sub == 2: plan = [(x, 0) for x, _ in plan]; ops = [o if isinstance(o, str) else (o[0], 0) for o in ops]
    assert 1 <= n <= LIM[sub][0] and 1 <= m <= LIM[sub][1] and "Q" in ops
    assert all(abs(c) <= 500 and c % 2 == 0 for v in plan + [o for o in ops if not isinstance(o, str)] for c in v)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    s = f"{n}\n" + "".join(f"{x} {y}\n" for x, y in plan) + f"{m}\n" + "".join(o + "\n" if isinstance(o, str) else f"C {o[0]} {o[1]}\n" for o in ops)
    assert len(s) < 4_000_000
    open(os.path.join(d, f"{idx:02d}.inp"), "w").write(s)
ev = lambda K: 2 * rng.randint(-(K // 2), K // 2)
vec = lambda K: (ev(K), ev(K))
# kế hoạch
rnd = lambda n, K=500: [vec(K) for _ in range(n)]
def osc(n, K=500):
    """Luôn kéo về phía gốc: cắt trục rất nhiều."""
    r = []; p = [1, 1]
    for _ in range(n):
        v = []
        for k in (0, 1):
            c = 2 * rng.randint(0, K // 2) * (-1 if p[k] > 0 else 1); v.append(c); p[k] += c
        r.append(tuple(v))
    return r
zig = lambda n: [(-2, -2) if i % 2 == 0 else (2, 2) for i in range(n)]            # qua đúng gốc ở mỗi bước
bigzig = lambda n: [(-500, 500) if i % 2 == 0 else (500, -500) for i in range(n)]
far = lambda n: [(500, -500)] * (n // 2) + [(-500, 500)] * (n - n // 2)
one = lambda n, a=-500, b=-500: [(a, b)] * n
zero = lambda n: [(0, 0)] * n
# lệnh
def mix(m, wt, K=500):
    k = rng.choices("FBCQ", wt, k=m); r = [vec(K) if c == "C" else c for c in k]; r[-1] = "Q"; return r
def cq(m, K=500): return [vec(K) if i % 2 == 0 else "Q" for i in range(m - m % 2)]          # chỉ sửa vector 1
def sweep(m, n, K=500, each=3):
    """Đi hết mảng rồi quay lại; cứ `each` bước thì sửa và hỏi."""
    r = []; d = "F"; c = 0
    while len(r) < m:
        r.append(d); c += 1
        if c % each == 0: r += [vec(K), "Q"]
        if c == n + 3: d = "B" if d == "F" else "F"; c = 0                                    # vượt biên vài bước
    r = r[:m]; r[-1] = "Q"; return r
def goto(m, pos, K=500): return ["F"] * pos + mix(m - pos, (1, 1, 2, 3), K)
def edges(m, K=500):
    """Đẩy con trỏ quá đầu mảng rồi sửa, kiểm tra việc giữ nguyên vị trí."""
    r = []
    while len(r) < m: r += ["B"] * rng.randint(1, 4) + [vec(K), "Q"] + ["F"] * rng.randint(1, 4) + [vec(K), "Q"]
    r = r[:m]; r[-1] = "Q"; return r
def big(m):
    """Đổi giữa hai cực trị ở vector đầu: cả đường dời đi rồi dời về."""
    return [rng.choice([(500, 500), (-500, -500), (500, -500), (0, 0)]) if i % 2 == 0 else "Q" for i in range(m - m % 2)]
w(1, [(6, 2), (0, -6), (-2, 2), (-6, -8), (4, 0)], ["Q", (4, 4), "Q", "F", "F", "F", (-6, -2), "Q", "B", "B", (-4, -6), "Q"])
w(1, [(-2, -2)], ["Q", "B", "Q", "F", "Q", (0, 0), "Q", "F", (-4, 2), "Q"]); w(1, rnd(4, 4), edges(200, 4)); w(1, rnd(30, 4), mix(1000, (2, 2, 2, 3), 4))
w(1, zig(1000), cq(1000, 4)); w(1, osc(1000), mix(1000, (3, 1, 2, 3))); w(1, osc(1000, 10), sweep(1000, 1000, 10)); w(1, rnd(1000), mix(1000, (1, 1, 1, 2)))
w(1, far(1000), big(1000)); w(1, osc(5, 6), sweep(1000, 5, 6, 1)); w(1, osc(997, 40), goto(1000, 600, 40)); w(1, zero(1000), mix(1000, (3, 1, 3, 3), 6))
for s, n, m in ((2, 50000, 100000), (3, 50000, 100000)):
    w(s, osc(n), cq(m)); w(s, osc(n, 8), cq(m, 8)); w(s, rnd(n), mix(m, (3, 1, 3, 3))); w(s, zig(n), sweep(m, n, 6)); w(s, far(n), big(m)); w(s, osc(n), mix(m, (0, 0, 1, 40)))
    w(s, osc(n, 100), sweep(m, n, 100, 1)); w(s, bigzig(n), goto(m, n // 2)); w(s, osc(200), sweep(m, 200, 500, 2)); w(s, osc(2, 4), edges(m, 4)); w(s, osc(n, 20), goto(m, n + 5, 20))
    w(s, zero(n), sweep(m, n, 10, 4))
N, M = 100000, 300000
w(4, osc(N), cq(M // 2)); w(4, osc(N, 6), cq(M, 6)); w(4, zig(N), big(M)); w(4, far(N), big(M // 2)); w(4, one(N, 500, -500), sweep(M, N)); w(4, rnd(N), mix(M, (3, 1, 2, 3)))
w(4, osc(N, 60), sweep(M, N, 60, 1)); w(4, bigzig(N), goto(M, N // 2)); w(4, osc(N, 200), goto(M, N + 10, 200)); w(4, osc(300), sweep(M, 300, 500, 1)); w(4, osc(1), edges(M, 6))
w(4, zero(N), sweep(M, N, 8, 5)); w(4, osc(N, 30), mix(M, (1, 1, 1, 6), 30)); w(4, far(N), ["F"] * (N - 1) + sweep(M - N + 1, 50))
assert idx == 50
