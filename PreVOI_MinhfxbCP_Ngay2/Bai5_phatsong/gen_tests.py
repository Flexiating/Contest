"""Sinh 50 test cho PHATSONG vào tests/subK/NN.inp. Chạy: python3 -I gen_tests.py <thư mục ra>

Sub1 01-08 (N <= 300), sub2 09-18 (N <= 5000), sub3 19-28 (đường thẳng), sub4 29-38 (r <= 20), sub5 39-50.
01, 02 là ví dụ. Dáng cây: ngẫu nhiên, đường thẳng, sao, sâu róm, chổi, nhị phân, nhiều đường dài chụm một đỉnh.
Kiểu khoảng: rộng (gần như mọi cặp đạt, đáp án ~5*10^9, bắt lỗi int và O(N^2) có cắt nhánh), trượt dần theo đỉnh,
quanh một tâm, toạ độ nhỏ (nhiều trường hợp R - L = K đúng bằng biên). Nhãn đỉnh và thứ tự cạnh được xáo. Seed cố định."""
import random, sys, os
OUT = sys.argv[1]; rng = random.Random(20270505); G = 10 ** 9
idx = 0
def w(sub, K, n, E, shuf=True):
    """E: danh sách (u, v, l, r) với đỉnh 1..n."""
    global idx; idx += 1
    assert 1 <= n <= 100000 and 1 <= K <= G and len(E) == n - 1
    assert all(0 <= l < r <= G for _, _, l, r in E)
    assert sub != 1 or n <= 300
    assert sub != 2 or n <= 5000
    assert sub != 4 or all(r <= 20 for *_, r in E)
    if sub == 3: assert all(e[0] == i + 1 and e[1] == i + 2 for i, e in enumerate(E))
    elif shuf:
        q = list(range(1, n + 1)); rng.shuffle(q)
        E = [(q[u - 1], q[v - 1], l, r) if rng.random() < .5 else (q[v - 1], q[u - 1], l, r) for u, v, l, r in E]; rng.shuffle(E)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, f"{idx:02d}.inp"), "w") as f:
        f.write(f"{n} {K}\n" + "".join(f"{u} {v} {l} {r}\n" for u, v, l, r in E))
# dáng cây: trả về cha của 2..n
line = lambda n: [i - 1 for i in range(2, n + 1)]
star = lambda n: [1] * (n - 1)
rand = lambda n: [rng.randint(1, i - 1) for i in range(2, n + 1)]
near = lambda n, k: [rng.randint(max(1, i - k), i - 1) for i in range(2, n + 1)]
binary = lambda n: [i // 2 for i in range(2, n + 1)]
cater = lambda n: [i - 1 if i <= n // 2 else i - n // 2 for i in range(2, n + 1)]
broom = lambda n: [i - 1 if i <= n // 2 else n // 2 for i in range(2, n + 1)]
def legs(n, c): return [1 if i <= c + 1 else i - c for i in range(2, n + 1)]
# kiểu khoảng: trả về list (l, r)
def uni(n, M): return [tuple(sorted(rng.sample(range(M + 1), 2))) for _ in range(n - 1)]
def wide(n, M, e): return [(rng.randint(0, e), rng.randint(M - e, M)) for _ in range(n - 1)]
def slide(n, M, W, j):
    """Khoảng rộng W trượt dần theo chỉ số đỉnh, có nhiễu j."""
    r = []
    for i in range(n - 1):
        l = max(0, min(M - 1, i * (M - W) // max(1, n) + rng.randint(-j, j))); r.append((l, max(l + 1, min(M, l + W + rng.randint(-j, j)))))
    return r
def center(n, M):
    c = M // 2; return [(c - int(c * rng.random() ** .3), c + 1 + int((M - c - 1) * rng.random() ** .3)) for _ in range(n - 1)]
def bad(I, k, M):
    for i in rng.sample(range(len(I)), k): l = rng.randint(0, M - 1); I[i] = (l, l + 1)
    return I
def mk(p, I): return len(p) + 1, [(q, i + 2, *I[i]) for i, q in enumerate(p)]
def t(sub, K, p, I, **k): w(sub, K, *mk(p, I), **k)
# sub1
w(1, 3, 5, [(1, 2, 0, 10), (2, 3, 4, 9), (2, 4, 2, 6), (4, 5, 1, 5)], False)
w(1, 2, 4, [(1, 2, 0, 3), (1, 3, 2, 6), (1, 4, 1, 4)], False)
w(1, 1, 1, [])
t(1, 4, rand(300), wide(300, 12, 5))
t(1, 100, line(300), slide(300, 1000, 400, 20))
t(1, 3, near(300, 3), center(300, 20))
t(1, G // 3, binary(300), wide(300, G, G // 3))
t(1, 1, cater(299), bad(center(299, 20), 6, 20))
# sub2
t(2, 1, rand(5000), wide(5000, G, 1000))
t(2, 6, near(5000, 3), wide(5000, 14, 4))
t(2, G // 2, line(5000), slide(5000, G, G // 2 + G // 5, G // 50))
t(2, 5, star(5000), uni(5000, 20))
t(2, 2, cater(5000), center(5000, 40))
t(2, 100000, binary(5000), center(5000, G))
t(2, 10 ** 8, legs(5000, 60), slide(5000, G, 6 * 10 ** 8, 10 ** 7))
t(2, 7, broom(5000), bad(wide(5000, 20, 6), 12, 20))
t(2, G, rand(5000), [(0, G)] * 4999)
t(2, 1000, near(4999, 40), slide(4999, 100000, 40000, 3000))
# sub3: đường thẳng 1-2-...-N
L = lambda K, n, I: t(3, K, line(n), I)
L(1, 100000, wide(100000, 10 ** 6, 1000))
L(200000, 100000, slide(100000, 10 ** 6, 300000, 5000))
L(5, 100000, uni(100000, 40))
L(5, 100000, wide(100000, 17, 6))
L(1000, 100000, bad(center(100000, 10 ** 6), 30, 10 ** 6))
L(G, 60000, [(0, G)] * 59999)
L(300, 100000, bad(wide(100000, 1000, 350), 500, 1000))
L(10 ** 8, 60000, slide(60000, G, 3 * 10 ** 8, 10 ** 7))
L(3, 100000, bad([(i // 5000, i // 5000 + 6) for i in range(99999)], 100, 25))
L(1, 100000, bad(wide(100000, 50, 5), 15, 50))
# sub4: r <= 20
t(4, 1, rand(100000), wide(100000, 20, 9))
t(4, 8, near(100000, 4), wide(100000, 20, 6))
t(4, 2, line(100000), slide(100000, 20, 8, 1))
t(4, 3, star(100000), uni(100000, 20))
t(4, 3, cater(100000), bad(center(100000, 20), 200, 20))
t(4, 20, binary(100000), bad([(0, 20)] * 99999, 50, 20))
t(4, 5, broom(100000), wide(100000, 20, 8))
t(4, 8, legs(100000, 300), slide(100000, 20, 12, 1))
t(4, 1, near(100000, 100), bad(wide(100000, 20, 9), 400, 20))
t(4, 4, rand(100000), uni(100000, 20))
# sub5
t(5, 1, line(100000), wide(100000, 10 ** 6, 499999))
t(5, 400000, near(100000, 5), slide(100000, 10 ** 6, 600000, 10000))
t(5, 1000, star(100000), uni(100000, 10 ** 6))
t(5, 5, cater(100000), bad(wide(100000, 1000, 450), 20, 1000))
t(5, 10 ** 5, broom(100000), bad(wide(100000, 10 ** 6, 440000), 10, 10 ** 6))
t(5, 600000, rand(100000), center(100000, 10 ** 6))
t(5, 10, legs(100000, 400), bad(center(100000, 1000), 300, 1000))
t(5, 250000, binary(100000), wide(100000, 10 ** 6, 400000))
t(5, 6 * 10 ** 8, line(80000), slide(80000, G, 7 * 10 ** 8, 10 ** 6))
t(5, 30, near(100000, 1000), wide(100000, 100, 36))
t(5, 20000, legs(100000, 2), wide(100000, 10 ** 6, 499999))
t(5, 10 ** 7, near(80000, 2), bad(wide(80000, G, 4 * 10 ** 8), 60, G))
assert idx == 50, idx
