"""Sinh 50 test cho HEDGEHOG vao tests/subK/NN.inp. Chay: python3 -I gen_tests.py <thu muc ra>

Kieu diem: ngau nhien, luoi nho (nhieu diem trung x / y), gan duong cheo (chuoi dai), dai cheo nguoc (lop rong),
"gadget" (moi cum co hai chuoi tao / le khong tron duoc voi nhau -> tap hieu co lo hong, loi giai chi giu
[min, max] se sai), cum diem doc duong cheo. Seed co dinh.
Sub1 01-06 (N <= 400), sub2 07-14 (<= 5000), sub3 15-24 (<= 2e4), sub4 25-36 (<= 5e4), sub5 37-50 (<= 9e4)."""
import random, sys, os

OUT = sys.argv[1]
rng = random.Random(20261222)
LIM = {1: 400, 2: 5000, 3: 20000, 4: 50000, 5: 90000}

def write(sub, idx, pts):
    n = len(pts)
    assert 1 <= n <= LIM[sub] and len(set((x, y) for x, y, _ in pts)) == n
    assert all(1 <= x <= n and 1 <= y <= n and t in (1, 2) for x, y, t in pts)
    rng.shuffle(pts)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, f"{idx:02d}.inp"), "w") as f:
        f.write(f"{n}\n" + "\n".join(f"{x} {y} {t}" for x, y, t in pts) + "\n")

def color(xy, mode="mix"):
    if mode == "apple": return [(x, y, 1) for x, y in xy]
    if mode == "pear": return [(x, y, 2) for x, y in xy]
    if mode == "parity": return [(x, y, 1 + (x + y) % 2) for x, y in xy]
    p = rng.choice([0.5, 0.5, 0.3, 0.7, 0.45]) if mode == "mix" else mode
    return [(x, y, 1 if rng.random() < p else 2) for x, y in xy]

def fill_random(n, pts, box=None):
    """Them diem ngau nhien (toa do 1..box) cho du n diem phan biet."""
    box = box or n; s = set(pts)
    while len(s) < n: s.add((rng.randint(1, box), rng.randint(1, box)))
    return list(s)

def rand_pts(n): return fill_random(n, [])
def grid_pts(n, g=None):
    g = g or max(2, int((n * rng.uniform(1.05, 2)) ** .5))
    return fill_random(n, [], min(n, max(g, int(n ** .5) + 1)))
def diag_pts(n, r):
    s = set()
    while len(s) < n:
        t = rng.randint(1, n); s.add((t, min(n, max(1, t + rng.randint(-r, r)))))
    return list(s)
def anti_pts(n, r):
    s = set()
    while len(s) < n:
        t = rng.randint(1, n); s.add((t, min(n, max(1, n + 1 - t + rng.randint(-r, r)))))
    return list(s)
def cluster_pts(n, k):
    s = set(); size = max(2, n // k)
    while len(s) < n:
        c = rng.randrange(k) * size; s.add((min(n, c + rng.randint(1, size)), min(n, c + rng.randint(1, size))))
    return list(s)

def gadgets(lens, kinds, noise=0):
    """Cum g chiem o vuong canh 2*l doc duong cheo: chuoi A (i, i+l) va chuoi B (i+l, i), i = 1..l.
    Chuoi dai nhat lay tron A hoac tron B o moi cum. kinds[g] = (so tao o A, so tao o B)."""
    pts = []; o = 0
    for l, (a, b) in zip(lens, kinds):
        ca = [1] * a + [2] * (l - a); rng.shuffle(ca)
        cb = [1] * b + [2] * (l - b); rng.shuffle(cb)
        for i in range(1, l + 1):
            pts.append((o + i, o + i + l, ca[i - 1])); pts.append((o + i + l, o + i, cb[i - 1]))
        o += 2 * l
    n = o + noise
    if noise:
        have = {(x, y) for x, y, _ in pts}; extra = set()
        while len(extra) < noise:
            p = (rng.randint(1, n), rng.randint(1, n))
            if p not in have: extra.add(p)
        pts += color(list(extra))
    return pts

def gadget_case(n, big, noise=0):
    """Mot cum lon: A toan tao, B toan le (lech +-lb). Cac cum nho con lai gan can bang (A, B hon kem nhau toi da
    1 qua tao, tong do lech nho hon lb): tap hieu tach thanh hai khoi quanh -lb va +lb, khoang giua bi hong."""
    budget = n - noise; lens, kinds = [], []
    lb = max(1, int(budget * big) // 2)
    lens.append(lb); kinds.append((lb, 0)); budget -= 2 * lb
    slack = lb - 1
    while budget >= 2:
        l = min(budget // 2, rng.randint(1, 6)); a = rng.randint(0, l); b = a
        if slack > 0 and rng.random() < .3:
            b = max(0, min(l, a + rng.choice([-1, 1])))
            if b != a: slack -= 1
        lens.append(l); kinds.append((a, b)); budget -= 2 * l
    order = list(range(len(lens))); rng.shuffle(order)
    return gadgets([lens[i] for i in order], [kinds[i] for i in order], noise + budget)

def subset_gadgets(n, noise=0):
    """Cac cum A toan tao, B toan le, do dai 1, 3, 9, 27, ... (moi do dai mot lan): tap hieu la cac tong +-1 +-3 +-9 ...
    nen co lo hong quanh 0. Phan con lai la cac cum can bang (A va B cung so tao)."""
    budget = n - noise; lens, kinds = [], []
    l = rng.choice([1, 2])
    while 2 * l <= budget // 2:
        lens.append(l); kinds.append((l, 0)); budget -= 2 * l; l *= 3
    while budget >= 2:
        l = min(budget // 2, rng.randint(1, 8)); a = rng.randint(0, l)
        lens.append(l); kinds.append((a, a)); budget -= 2 * l
    order = list(range(len(lens))); rng.shuffle(order)
    return gadgets([lens[i] for i in order], [kinds[i] for i in order], noise + budget)

idx = 0
def w(sub, pts): global idx; idx += 1; write(sub, idx, pts)

# sub1 01-06
d = os.path.join(OUT, "sub1"); os.makedirs(d, exist_ok=True)
open(os.path.join(d, "01.inp"), "w").write("4\n1 2 1\n2 1 2\n3 1 1\n4 3 2\n"); idx = 1
w(1, [(1, 1, 2)])
w(1, gadgets([2], [(2, 0)]))                                    # (1,3) (2,4) tao, (3,1) (4,2) le: dap an 2 2
w(1, color(rand_pts(400)))
w(1, gadget_case(400, 0.3))
w(1, subset_gadgets(400))
# sub2 07-14
w(2, color(rand_pts(5000)))
w(2, color(grid_pts(5000)))
w(2, color(diag_pts(5000, 30)))
w(2, color(anti_pts(5000, 400)))
w(2, gadget_case(5000, 0.2))
w(2, subset_gadgets(5000, 50))
w(2, color(cluster_pts(5000, 12), "parity"))
w(2, color(rand_pts(4999), "apple"))
# sub3 15-24
w(3, color(rand_pts(20000)))
w(3, color(grid_pts(20000)))
w(3, color(diag_pts(20000, 60)))
w(3, color(anti_pts(20000, 2000)))
w(3, gadget_case(20000, 0.1))
w(3, gadget_case(20000, 0.4, 200))
w(3, subset_gadgets(20000))
w(3, color(cluster_pts(20000, 40)))
w(3, color(diag_pts(20000, 3), "parity"))
w(3, color(rand_pts(20000), 0.5))
# sub4 25-36
w(4, color(rand_pts(50000)))
w(4, color(grid_pts(50000)))
w(4, color(diag_pts(50000, 10)))
w(4, color(diag_pts(50000, 200)))
w(4, color(anti_pts(50000, 3000)))
w(4, gadget_case(50000, 0.05))
w(4, gadget_case(50000, 0.3, 1000))
w(4, subset_gadgets(50000))
w(4, subset_gadgets(50000, 5000))
w(4, color(cluster_pts(50000, 100)))
w(4, color(rand_pts(50000), "pear"))
w(4, color(grid_pts(50000, 300), "parity"))
# sub5 37-50
w(5, color(rand_pts(90000)))
w(5, color(rand_pts(90000), 0.5))
w(5, color(grid_pts(90000)))
w(5, color([(i, i) for i in range(1, 90001)]))                     # mot chuoi dai 90000
w(5, color(diag_pts(90000, 2), "parity"))
w(5, color(diag_pts(90000, 20)))
w(5, color(diag_pts(90000, 500)))
w(5, color(anti_pts(90000, 6000)))
w(5, gadget_case(90000, 0.02))
w(5, gadget_case(90000, 0.25, 3000))
w(5, subset_gadgets(90000))
w(5, subset_gadgets(90000, 9000))
w(5, color(cluster_pts(90000, 300)))
w(5, color(grid_pts(90000, 400), 0.48))
assert idx == 50, idx
print("50 test")
