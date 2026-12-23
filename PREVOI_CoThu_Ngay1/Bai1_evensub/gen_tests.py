"""Sinh 50 test cho EVENSUB vào tests/subK/NN.inp. Chạy: python3 -I gen_tests.py <thư mục ra>

Sub1 01-17 (n <= 1000), sub2 18-32 (a_i <= 3), sub3 33-50 (n tới 10^5, a_i tới 10^9). 01, 02 là ví dụ.
Kiểu dãy: ngẫu nhiên, ít giá trị (nhiều phần tử bằng nhau), toàn bằng nhau / toàn chẵn (đáp án ~5*10^9, bắt lỗi int),
tăng, giảm, đồi, thung lũng, răng cưa, biên độ nở dần (max và min đổi liên tục, bắt code nhảy theo lần đổi). Seed cố định."""
import random, sys, os
OUT = sys.argv[1]; rng = random.Random(20261223); G = 10 ** 9; idx = 0
def w(sub, a):
    global idx; idx += 1; n = len(a)
    assert 1 <= n <= 10 ** 5 and all(1 <= x <= G for x in a)
    assert sub != 1 or n <= 1000
    assert sub != 2 or max(a) <= 3
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    open(os.path.join(d, f"{idx:02d}.inp"), "w").write(f"{n}\n{' '.join(map(str, a))}\n")
R = lambda n, lo=1, hi=G: [rng.randint(lo, hi) for _ in range(n)]
inc = lambda n: sorted(rng.sample(range(1, G + 1), n))
dec = lambda n: inc(n)[::-1]
step1 = lambda n: [G - n + i + 1 for i in range(n)]
def hill(n): a = inc(n); return a[::2] + a[1::2][::-1]
def valley(n): a = inc(n); return a[::-1][::2] + a[::-1][1::2][::-1]
def saw(n, k): return [min(G, max(1, (i % k) * (G // k) + rng.randint(1, 9))) for i in range(n)]
def grow(n): return [G // 2 + (i if i % 2 else -i) * 4000 + rng.randint(0, 3) for i in range(n)]   # max, min đổi ở mỗi bước
def shrink(n): return grow(n)[::-1]
even = lambda a: [x if x % 2 == 0 else x + 1 for x in a]
def runs(n, vals, m): 
    a = []
    while len(a) < n: a += [rng.choice(vals)] * rng.randint(1, m)
    return a[:n]
w(1, [4, 5, 2, 6, 3]); w(1, [4, 3, 6, 8, 4, 3, 5, 1, 6]); w(1, [G]); w(1, [1, G]); w(1, [2, G])
w(1, R(30, 1, 5)); w(1, R(300, 1, 10)); w(1, R(1000)); w(1, R(1000, G - 20, G)); w(1, [7] * 1000); w(1, inc(1000)); w(1, dec(1000))
w(1, hill(999)); w(1, grow(1000)); w(1, shrink(1000)); w(1, runs(1000, [1, 2, 3, 4, 5, 6], 40)); w(1, saw(1000, 31))
N = 10 ** 5
w(2, [2]); w(2, [3, 2, 1, 2, 3, 1]); w(2, R(1000, 1, 3)); w(2, R(N, 1, 3)); w(2, R(N, 1, 2)); w(2, R(N, 2, 3)); w(2, [3] * N)
w(2, [rng.choice([1, 3]) for _ in range(N)]); w(2, [1] * 33333 + [2] * 33333 + [3] * 33334); w(2, [2] * 50000 + [1] * 49999 + [3])
w(2, runs(N, [1, 2, 3], 5000)); w(2, runs(N, [1, 2, 2, 2, 3], 300)); w(2, [2 if i % 1000 else 1 + 2 * (i // 1000 % 2) for i in range(N)])
w(2, [1] + [2] * (N - 2) + [3]); w(2, [i % 3 + 1 for i in range(N)])
w(3, R(5000)); w(3, R(N)); w(3, R(N, 1, 100)); w(3, R(N, G - 5, G)); w(3, [G] * N); w(3, even(R(N, 1, G - 1))); w(3, inc(N)); w(3, dec(N))
w(3, step1(N)); w(3, hill(N)); w(3, valley(N)); w(3, grow(N)); w(3, shrink(N)); w(3, saw(N, 317)); w(3, runs(N, R(50), 3000))
w(3, saw(N, 50000)); w(3, grow(N // 2) + shrink(N // 2)); w(3, inc(N // 2) + R(N // 2))
assert idx == 50
