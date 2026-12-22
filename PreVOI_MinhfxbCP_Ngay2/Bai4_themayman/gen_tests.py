"""Sinh 50 test cho THEMAYMAN vào tests/subK/NN.inp. Chạy: python3 -I gen_tests.py <thư mục ra>

Sub1 01-08 (N <= 200, a <= 50), sub2 09-18 (N <= 5000), sub3 19-28 (a <= 10), sub4 29-38 (K = 2), sub5 39-50.
01, 02 là ví dụ. Kiểu dãy: ngẫu nhiên từ một nhóm ít giá trị; đi giữa các trạng thái véctơ số mũ (nhiều đoạn
may mắn); toàn số 1 (đáp án ~2*10^10, bắt lỗi int); nhiều số nguyên tố lớn khác nhau (bắt băm yếu);
khối lặp lại K lần; số mũ vượt K nhiều vòng (bắt lỗi quên lấy dư). Seed cố định."""
import random, sys, os
OUT = sys.argv[1]; rng = random.Random(20270404); V = 10 ** 6
sv = bytearray([1]) * (V + 1); sv[0] = sv[1] = 0
for i in range(2, 1001):
    if sv[i]: sv[i * i::i] = bytes(len(range(i * i, V + 1, i)))
PR = [i for i in range(V + 1) if sv[i]]
idx = 0
def w(sub, K, a):
    global idx; idx += 1; n = len(a)
    assert 1 <= n <= 200000 and 2 <= K <= 10 ** 9 and all(1 <= x <= V for x in a)
    assert sub != 1 or (n <= 200 and max(a) <= 50)
    assert sub != 2 or n <= 5000
    assert sub != 3 or max(a) <= 10
    assert sub != 4 or K == 2
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, f"{idx:02d}.inp"), "w") as f: f.write(f"{n} {K}\n{' '.join(map(str, a))}\n")
def pool(n, p): return [rng.choice(p) for _ in range(n)]
def rnd(n, m=V): return [rng.randint(1, m) for _ in range(n)]
def walk(n, K, ps, m=V, reset=0.3):
    """Mỗi bước hoặc quay về đúng một trạng thái cũ (nếu nhân được không quá m), hoặc đi tiếp một thừa số."""
    st = [0] * len(ps); old = [tuple(st)]; r = []
    for _ in range(n):
        x = 1
        if rng.random() < reset:
            t = rng.choice(old[-50:]); y = 1
            for p, a, b in zip(ps, st, t):
                y *= p ** ((b - a) % K)
                if y > m: break
            if y <= m: x = y; st = list(t)
        if x == 1 and rng.random() < 0.9:
            for _ in range(rng.randint(1, 3)):
                j = rng.randrange(len(ps))
                if x * ps[j] <= m: x *= ps[j]; st[j] = (st[j] + 1) % K
        old.append(tuple(st)); r.append(x)
    return r
def period(n, K, blk): return ((blk * K) * (n // (len(blk) * K) + 1))[:n]
def bigprimes(n, c, K):
    """Số nguyên tố lớn; cặp số giống nhau đứng cạnh nhau tạo đoạn may mắn."""
    q = rng.sample(PR[-60000:], c); r = []
    while len(r) < n: r += [rng.choice(q)] * rng.choice([1, 1, K, K, 2 * K])
    return r[:n]
def semi(n, m=1000):
    s = [p for p in PR if p < m]; return [rng.choice(s) * rng.choice(s) for _ in range(n)]
def noise(a, k, m=V):
    for i in rng.sample(range(len(a)), k): a[i] = rng.randint(1, m)
    return a
# sub1
w(1, 2, [2, 8, 3, 12, 1])
w(1, 3, [4, 2, 9, 6, 4])
w(1, 2, [1])
w(1, 2, rnd(200, 50))
w(1, 3, walk(200, 3, [2, 3, 5], 50))
w(1, 5, pool(200, [2, 4, 8, 16, 32]))
w(1, 10 ** 9, pool(200, [1, 1, 1, 7, 48]))
w(1, 4, period(199, 4, [6, 35, 1, 22, 49]))
# sub2
w(2, 2, walk(5000, 2, [2, 3, 5, 7, 11, 13]))
w(2, 3, walk(5000, 3, [2, 3, 5, 7]))
w(2, 7, period(5000, 7, [999983, 720720, 30030, 524288]))
w(2, 2, rnd(5000))
w(2, 2, bigprimes(5000, 40, 2))
w(2, 50, pool(5000, [2, 4, 1024, 524288]))
w(2, 10 ** 9, [1] * 5000)
w(2, 4, noise(walk(4999, 4, [2, 3, 5]), 30))
w(2, 100, noise(period(5000, 100, [6, 10, 15]), 2))
w(2, 3, semi(5000, 12))
# sub3
w(3, 2, pool(200000, list(range(1, 11))))
w(3, 3, pool(200000, list(range(1, 11))))
w(3, 10 ** 9, [1] * 200000)
w(3, 1000, pool(200000, [2, 4, 8, 1]))
w(3, 17, walk(200000, 17, [2, 3, 5, 7], 10))
w(3, 40, period(200000, 40, [6, 10, 7, 9, 1]))
w(3, 60000, [8] * 199999)
w(3, 5, walk(200000, 5, [2, 3], 10))
w(3, 97, pool(150000, [7, 7, 7, 5]))
w(3, 999999937, noise([1] * 200000, 25, 10))
# sub4
w(4, 2, rnd(200000))
w(4, 2, walk(200000, 2, PR[:10]))
w(4, 2, bigprimes(200000, 50000, 2))
w(4, 2, [x * x for x in rnd(200000, 1000)])
w(4, 2, walk(200000, 2, PR[:40], V, 0.6))
w(4, 2, period(200000, 2, rnd(1000)))
w(4, 2, semi(200000))
w(4, 2, noise([x * x for x in rnd(200000, 1000)], 40))
w(4, 2, period(200000, 2, rnd(49999)))
w(4, 2, pool(200000, [2, 3, 6, 510510, 30030, 999983]))
# sub5
w(5, 3, rnd(200000))
w(5, 3, walk(200000, 3, PR[:8]))
w(5, 4, bigprimes(200000, 40000, 4))
w(5, 1000, period(200000, 1000, rnd(100)))
w(5, 5, walk(200000, 5, PR[:5], V, 0.5))
w(5, 200, pool(200000, [524288, 2, 1024]))
w(5, 3, [x ** 3 for x in rnd(200000, 100)])
w(5, 10 ** 9, noise([1] * 200000, 60))
w(5, 6, noise(period(200000, 6, [720720, 999983, 510510, 994009, 1]), 10))
w(5, 3, semi(200000, 20))
w(5, 1900000, [524288] * 200000)
w(5, 7, period(200000, 7, rnd(9999)))
assert idx == 50, idx
