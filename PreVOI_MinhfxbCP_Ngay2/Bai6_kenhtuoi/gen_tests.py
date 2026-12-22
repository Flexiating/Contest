"""Sinh 50 test cho KENHTUOI vào tests/subK/NN.inp. Chạy: python3 -I gen_tests.py <thư mục ra>

Sub1 01-08 (N <= 7), sub2 09-18 (N <= 2000), sub3 19-28 (p_v = v-1), sub4 29-38 (w = 1), sub5 39-50.
01, 02 là ví dụ. Dáng cây: đường thẳng, ngẫu nhiên, sao, nhị phân, sâu róm (lá có chỉ số nhỏ hoặc lớn hơn nhánh chính:
hai kiểu gộp heap không so kích thước đều thành O(N^2)), nhiều nhánh dài. Độ cao: ngẫu nhiên, tăng dần xuống lá
(vi phạm nhiều, heap to), giảm dần, bậc thang, toàn 10^9 hoặc -10^9 (đáp án cỡ 10^17). Seed cố định."""
import random, sys, os
OUT = sys.argv[1]; rng = random.Random(20270606); G = 10 ** 9
idx = 0
def w(sub, p, a, W, d):
    """p, d: của hồ 2..n; a, W: của hồ 1..n."""
    global idx; idx += 1; n = len(a)
    assert 1 <= n <= 100000 and len(W) == n and len(p) == len(d) == n - 1
    assert all(1 <= q < v for v, q in enumerate(p, 2)) and all(0 <= x <= 1000 for x in d)
    assert all(-G <= x <= G for x in a) and all(1 <= x <= 1000 for x in W)
    assert sub != 1 or n <= 7
    assert sub != 2 or n <= 2000
    assert sub != 3 or all(q == v - 1 for v, q in enumerate(p, 2))
    assert sub != 4 or set(W) == {1}
    o = os.path.join(OUT, f"sub{sub}"); os.makedirs(o, exist_ok=True)
    with open(os.path.join(o, f"{idx:02d}.inp"), "w") as f:
        f.write(f"{n}\n{a[0]} {W[0]}\n" + "".join(f"{p[i]} {d[i]} {a[i + 1]} {W[i + 1]}\n" for i in range(n - 1)))
line = lambda n: [i - 1 for i in range(2, n + 1)]
star = lambda n: [1] * (n - 1)
rand = lambda n: [rng.randint(1, i - 1) for i in range(2, n + 1)]
near = lambda n, k: [rng.randint(max(1, i - k), i - 1) for i in range(2, n + 1)]
binary = lambda n: [i // 2 for i in range(2, n + 1)]
def legs(n, c): return [1 if i <= c + 1 else i - c for i in range(2, n + 1)]
# Sâu róm: nhánh chính là các số lẻ, lá là số chẵn (hi: lá i-1 nhỏ hơn con chính) hoặc ngược lại (lo: lá lớn hơn con chính).
def cater_hi(n): return [i - 1 if i % 2 == 0 else i - 2 for i in range(2, n + 1)]
def cater_lo(n): return [max(1, i - 2) if i % 2 == 0 else max(1, i - 3) for i in range(2, n + 1)]
def rnd(n, m=G): return [rng.randint(-m, m) for _ in range(n)]
def depth(p):
    d = [0, 0]
    for q in p: d.append(d[q] + 1)
    return d[1:]
def bydepth(p, s, noise):
    """Độ cao theo độ sâu: s = 1 càng sâu càng cao (vi phạm nhiều), s = -1 càng sâu càng thấp."""
    d = depth(p); m = max(d) or 1
    return [max(-G, min(G, s * (2 * G * x // m - G) + rng.randint(-noise, noise))) for x in d]
def steps(n, c):
    r = []
    while len(r) < n: r += [rng.randint(-G, G)] * rng.randint(1, c)
    return r[:n]
W = lambda n, m=1000: [rng.randint(1, m) for _ in range(n)]
def heavy(n): return [1000 if rng.random() < .02 else rng.randint(1, 5) for _ in range(n)]
D = lambda n, m=1000: [rng.randint(0, m) for _ in range(n - 1)]
def t(sub, p, a, ww, d=None): w(sub, p, a, ww, d or D(len(a)))
# sub1
w(1, [1, 1, 2], [5, 6, 3, 7], [2, 1, 4, 3], [1, 1, 0])
w(1, [1, 2], [10, 4, -1], [5, 1, 2], [3, 2])
w(1, [], [-7], [9], [])
t(1, rand(7), rnd(7, 10), W(7, 5), D(7, 3))
t(1, line(7), bydepth(line(7), 1, 100), W(7))
t(1, star(7), rnd(7, 5), W(7, 3), D(7, 2))
t(1, binary(7), rnd(7), W(7))
t(1, near(7, 2), rnd(7, 2000), W(7, 10))
# sub2
t(2, rand(2000), rnd(2000), W(2000))
t(2, line(2000), rnd(2000), W(2000))
t(2, star(2000), rnd(2000, 5000), heavy(2000))
t(2, near(2000, 3), bydepth(near(2000, 3), 1, G // 5), W(2000))
t(2, binary(2000), rnd(2000, 3000), W(2000, 10))
t(2, cater_hi(2000), steps(2000, 30), heavy(2000))
t(2, legs(2000, 40), rnd(2000, 50), W(2000, 2), D(2000, 3))
t(2, near(1999, 30), [G] * 1999, W(1999))
t(2, rand(2000), bydepth(rand(2000), -1, G // 3), W(2000))
t(2, line(2000), rnd(2000, 30), [1] * 2000, [0] * 1999)
# sub3
t(3, line(100000), rnd(100000), W(100000))
t(3, line(100000), bydepth(line(100000), 1, G // 10), W(100000))
t(3, line(100000), bydepth(line(100000), -1, G // 10), W(100000))
t(3, line(70000), steps(70000, 300), heavy(70000))
t(3, line(100000), [G] * 100000, [1000] * 100000, [1000] * 99999)
t(3, line(70000), rnd(70000, 20), W(70000, 3), D(70000, 1))
t(3, line(70000), [-G] * 35000 + [G] * 35000, [1000] * 70000)
t(3, line(100000), rnd(100000, 10 ** 7), heavy(100000))
t(3, line(50000), rnd(50000), [1] * 50000, [0] * 49999)
t(3, line(70000), [x // 2 for x in bydepth(line(70000), 1, G // 2)], W(70000, 30))
# sub4: w = 1
O = lambda n: [1] * n
t(4, line(100000), bydepth(line(100000), 1, G // 3), O(100000))
t(4, cater_hi(100000), rnd(100000), O(100000))
t(4, cater_lo(100000), rnd(100000), O(100000))
t(4, rand(100000), rnd(100000), O(100000))
t(4, star(70000), rnd(70000), O(70000))
t(4, near(100000, 3), rnd(100000, 10 ** 7), O(100000))
t(4, legs(70000, 200), steps(70000, 20), O(70000))
t(4, binary(70000), rnd(70000, 5000), O(70000))
t(4, near(70000, 50), rnd(70000, 9), O(70000), [0] * 69999)
t(4, legs(100000, 2), [G if i > 1 else -G for i in range(100000)], O(100000))
# sub5
t(5, rand(100000), rnd(100000), W(100000))
t(5, cater_hi(100000), rnd(100000), W(100000))
t(5, cater_lo(100000), rnd(100000), W(100000))
t(5, line(100000), rnd(100000), heavy(100000))
t(5, star(100000), [-G] + [G] * 99999, [1000] * 100000, [1000] * 99999)
t(5, near(100000, 3), bydepth(near(100000, 3), 1, G // 2), W(100000))
t(5, legs(100000, 300), rnd(100000), heavy(100000))
t(5, binary(100000), rnd(100000), W(100000))
t(5, near(100000, 1000), steps(100000, 50), W(100000))
t(5, line(50000) + [rng.randint(1, 50000) for _ in range(50000)], rnd(100000), W(100000))
t(5, legs(100000, 2), [-G if i < 40000 else G for i in range(100000)], [1000] * 100000)
t(5, near(100000, 8), rnd(100000, 10 ** 6), W(100000, 7))
assert idx == 50, idx
