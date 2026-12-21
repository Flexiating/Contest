"""Sinh 50 test cho SHOESORT vao tests/subK/NN.inp. Chay: python3 -I gen_tests.py <thu muc ra>

Sub1 01-08 (N <= 8, 01-02 la vi du), sub2 09-16 (moi chiec cung co), sub3 17-22 (N giay trai dung truoc,
|A_i| = |A_{i+N}|), sub4 23-34 (N <= 1000), sub5 35-50.
Nhieu test co dap an vuot 2^31 (bat loi tran so int) va kieu "doi ngay canh nhau nhung phai truoc trai"
(bat loi quen cong 1 khi chiec phai dung truoc). Seed co dinh."""
import random, sys, os

OUT = sys.argv[1]
rng = random.Random(20261224)

def check(sub, a):
    L = len(a); n = L // 2
    assert L % 2 == 0 and 1 <= n <= 100000
    assert all(x != 0 and abs(x) <= n for x in a)
    cnt = {}
    for x in a: cnt[x] = cnt.get(x, 0) + 1
    assert all(cnt.get(-x, 0) == c for x, c in cnt.items())
    if sub == 1: assert n <= 8
    if sub == 2: assert len({abs(x) for x in a}) == 1
    if sub == 3: assert all(a[i] < 0 for i in range(n)) and all(abs(a[i]) == abs(a[i + n]) for i in range(n))
    if sub == 4: assert n <= 1000

idx = 0
def w(sub, a):
    global idx; idx += 1
    check(sub, a)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, f"{idx:02d}.inp"), "w") as f:
        f.write(f"{len(a) // 2}\n" + " ".join(map(str, a)) + "\n")

def sizes(n, k):
    """n co (moi doi mot co), lay tu k gia tri khac nhau trong 1..n."""
    vals = rng.sample(range(1, n + 1), min(k, n))
    return [rng.choice(vals) for _ in range(n)]

def shuffled(n, k):
    s = sizes(n, k); a = [-x for x in s] + s; rng.shuffle(a); return a

def rights_then_lefts(n, k, rev=True):
    """Moi chiec phai dung truoc, roi moi chiec trai (thu tu co dao nguoc): dap an rat lon."""
    s = sizes(n, k); t = s[::-1] if rev else s[:]
    if not rev: rng.shuffle(t)
    return s + [-x for x in t]

def swapped_pairs(n, k):
    """Doi ngay canh nhau nhung chiec phai dung truoc: dap an = so doi."""
    a = []
    for x in sizes(n, k): a += [x, -x]
    return a

def far_partner(n):
    """Nua dau la mot hoan vi co, nua sau la hoan vi dao nguoc, trai/phai xen ke."""
    p = list(range(1, n + 1)); rng.shuffle(p)
    first = [(-x if i % 2 else x) for i, x in enumerate(p)]
    return first + [-x for x in first[::-1]]

def nearly_sorted(n, k, swaps):
    a = []
    for x in sizes(n, k): a += [-x, x]
    for _ in range(swaps):
        i = rng.randrange(len(a) - 1); a[i], a[i + 1] = a[i + 1], a[i]
    return a

def blocks(n, k, b):
    """Cac khoi, trong moi khoi giay xao tron; cac khoi dung theo thu tu."""
    s = sizes(n, k); a = []
    for i in range(0, n, b):
        part = [-x for x in s[i:i + b]] + s[i:i + b]; rng.shuffle(part); a += part
    return a

def interleave_same(n, k):
    """Moi co nhieu doi: trai cua co x dung o nua dau, phai o nua sau, xao tron trong tung nua."""
    s = sizes(n, k); L = [-x for x in s]; R = s[:]; rng.shuffle(L); rng.shuffle(R)
    return L + R if rng.random() < .5 else R + L

# sub1 01-08
for sample in ["2 1 -1 -2", "-2 2 2 -2 -2 2"]:
    w(1, list(map(int, sample.split())))
w(1, [1, -1])
w(1, [-1, 1])
w(1, rights_then_lefts(8, 8))
w(1, shuffled(8, 2))
w(1, shuffled(7, 7))
w(1, far_partner(8))
# sub2 09-16: moi chiec cung co
def same(n, kind):
    c = rng.randint(1, n)
    if kind == "rand": a = [-c] * n + [c] * n; rng.shuffle(a); return a
    if kind == "rl": return [c] * n + [-c] * n
    if kind == "alt": return [c, -c] * n
    if kind == "sorted": return [-c, c] * n
w(2, same(100000, "rand"))
w(2, same(100000, "rl"))
w(2, same(100000, "alt"))
w(2, same(1, "rl"))
w(2, same(1000, "rand"))
w(2, same(99999, "rand"))
w(2, same(100000, "sorted"))
w(2, same(2, "rl"))
# sub3 17-22: N trai truoc, cung thu tu co
def lefts_first(n, k):
    s = sizes(n, k); return [-x for x in s] + s
w(3, lefts_first(100000, 100000))
w(3, lefts_first(100000, 3))
w(3, lefts_first(65536, 1))
w(3, lefts_first(1, 1))
w(3, lefts_first(2, 2))
w(3, lefts_first(77777, 500))
# sub4 23-34: N <= 1000
w(4, shuffled(1000, 1000))
w(4, shuffled(1000, 5))
w(4, shuffled(1000, 1))
w(4, rights_then_lefts(1000, 1000))
w(4, rights_then_lefts(1000, 10, rev=False))
w(4, swapped_pairs(1000, 1000))
w(4, far_partner(1000))
w(4, nearly_sorted(1000, 30, 200))
w(4, blocks(1000, 1000, 7))
w(4, interleave_same(1000, 2))
w(4, shuffled(999, 300))
w(4, lefts_first(1000, 1000))
# sub5 35-50
w(5, shuffled(100000, 100000))
w(5, shuffled(100000, 10))
w(5, shuffled(100000, 2))
w(5, rights_then_lefts(100000, 100000))
w(5, rights_then_lefts(100000, 50, rev=False))
w(5, swapped_pairs(100000, 100000))
w(5, swapped_pairs(100000, 3))
w(5, far_partner(100000))
w(5, nearly_sorted(100000, 100000, 3000))
w(5, nearly_sorted(100000, 20, 100000))
w(5, blocks(100000, 100000, 50))
w(5, blocks(100000, 5, 1000))
w(5, interleave_same(100000, 4))
w(5, interleave_same(100000, 100000))
w(5, shuffled(54321, 1000))
w(5, same(100000, "rand"))
assert idx == 50, idx
print("50 test")
