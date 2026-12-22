"""Sinh 50 test cho TASK vao tests/subK/NN.inp. Chay: python3 -I gen_tests.py <thu muc ra>

Sub1 01-05 (k = 2), sub2 06-15 (n <= 100), sub3 16-25 (100 < n <= 1000), sub4 26-37 (moi b = 1), sub5 38-50.
01, 06, 07 la vi du. Kieu day: ngau nhien, giam/tang (ngan xep don dieu dai, bat loi giai duyet ca ngan xep),
a giam b tang, cac khoi muc cao thap (vi tri cat quan trong), gai nhon, bac thang, rang cua.
k lon (100 voi n = 10^4) va gia tri 10^9 lam tran int. Seed co dinh."""
import random, sys, os
OUT = sys.argv[1]; rng = random.Random(20261222); G = 10 ** 9
idx = 0
def w(sub, k, a, b):
    global idx; idx += 1; n = len(a)
    assert len(b) == n and 1 <= n <= 100000 and 1 <= k <= min(n, 100) and n * k <= 10 ** 6
    assert all(1 <= x <= G for x in a) and all(1 <= x <= G for x in b)
    assert sub != 1 or k == 2
    assert sub != 2 or n <= 100
    assert sub != 3 or 100 < n <= 1000
    assert sub != 4 or set(b) == {1}
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, f"{idx:02d}.inp"), "w") as f:
        f.write(f"{n} {k}\n{' '.join(map(str, a))}\n{' '.join(map(str, b))}\n")
def rnd(n, X=G): return [rng.randint(1, X) for _ in range(n)]
def dec(n, X=G): return sorted(rnd(n, X), reverse=True)
def inc(n, X=G): return sorted(rnd(n, X))
def blocks(n, c, X=G):
    """c khoi lien tiep, moi khoi mot muc tran; phan tu sat tran."""
    cut = sorted(rng.sample(range(1, n), c - 1)) if c > 1 else []; r = []
    for l, h in zip([0] + cut, cut + [n]):
        t = rng.randint(1, X); r += [rng.randint(max(1, t - t // 50), t) for _ in range(h - l)]
    return r
def spikes(n, c, X=G, base=None):
    base = base or max(1, X // 1000); r = rnd(n, base)
    for i in rng.sample(range(n), c): r[i] = rng.randint(X // 2, X)
    return r
def saw(n, p, X=G):
    """Rang cua giam: moi chu ky dai p di tu cao xuong thap, dinh cac chu ky giam dan."""
    c = n // p + 1; r = []
    for j in range(c):
        t = X - j * (X // (2 * c)); r += [max(1, t - i * (t // p)) for i in range(p)]
    return r[:n]
def near_dec(n, X=G): return [max(1, min(X, X - i * (X // (n + 1)) + rng.randint(-(X // 200), X // 200))) for i in range(n)]
def valley(n, X=G): h = n // 2; return dec(h, X) + inc(n - h, X)
def hill(n, X=G): h = n // 2; return inc(h, X) + dec(n - h, X)
one = lambda n: [1] * n
# sub1: k = 2
w(1, 2, [1, 4, 5, 1], [1, 1, 1, 1])
w(1, 2, dec(100000), inc(100000))
w(1, 2, hill(1000), hill(1000))
w(1, 2, rnd(2), rnd(2))
w(1, 2, near_dec(60000), spikes(60000, 30))
# sub2: n <= 100
w(2, 3, [4, 4, 2, 3, 1, 1], [2, 1, 3, 3, 7, 6])
w(2, 3, [8, 3, 3, 1, 7, 6], [3, 9, 6, 9, 7, 7])
w(2, 1, [G], [G])
w(2, 100, rnd(100), rnd(100))
w(2, 10, blocks(100, 12), blocks(100, 9))
w(2, 7, dec(100), inc(100))
w(2, 50, spikes(100, 20), spikes(100, 20))
w(2, 5, rnd(100, 3), rnd(100, 3))
w(2, 1, rnd(100), rnd(100))
w(2, 20, saw(99, 9), valley(99))
# sub3: 100 < n <= 1000
w(3, 100, rnd(1000), rnd(1000))
w(3, 10, blocks(1000, 15), blocks(1000, 12))
w(3, 30, dec(1000), inc(1000))
w(3, 100, blocks(1000, 120), blocks(1000, 90))
w(3, 5, spikes(1000, 8), spikes(1000, 8))
w(3, 50, saw(1000, 25), saw(1000, 40)[::-1])
w(3, 100, rnd(101), rnd(101))
w(3, 20, near_dec(1000), near_dec(1000))
w(3, 40, valley(1000), hill(1000))
w(3, 60, spikes(999, 200), blocks(999, 40))
# sub4: b = 1
w(4, 10, dec(100000), one(100000))
w(4, 10, blocks(100000, 14), one(100000))
w(4, 100, rnd(10000), one(10000))
w(4, 100, blocks(10000, 130), one(10000))
w(4, 10, near_dec(100000), one(100000))
w(4, 5, saw(100000, 5000), one(100000))
w(4, 100, near_dec(10000), one(10000))
w(4, 20, spikes(50000, 40), one(50000))
w(4, 10, valley(100000), one(100000))
w(4, 100, saw(10000, 80), one(10000))
w(4, 10, rnd(100000, 5), one(100000))
w(4, 50, hill(20000), one(20000))
# sub5
w(5, 10, near_dec(100000), near_dec(100000))
w(5, 10, dec(100000), inc(100000))
w(5, 100, blocks(10000, 120), blocks(10000, 100))
w(5, 100, near_dec(10000), near_dec(10000)[::-1])
w(5, 10, blocks(100000, 13), blocks(100000, 11))
w(5, 10, rnd(100000), rnd(100000))
w(5, 100, [G] * 10000, [G] * 10000)
w(5, 20, saw(50000, 500), saw(50000, 777)[::-1])
w(5, 10, spikes(100000, 25), spikes(100000, 25))
w(5, 100, spikes(10000, 150), spikes(10000, 150))
w(5, 1, rnd(100000), rnd(100000))
w(5, 50, valley(20000), hill(20000))
w(5, 10, near_dec(100000), saw(100000, 10000))
assert idx == 50, idx
print("50 test")
