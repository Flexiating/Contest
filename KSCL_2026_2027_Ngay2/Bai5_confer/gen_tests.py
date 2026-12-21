"""Sinh 50 test cho CONFER vao tests/subK/NN.inp. Chay: python3 -I gen_tests.py <thu muc ra>

Sub1 01-04 (moi cap khong giao nhau), sub2 05-16 (tong n <= 30, test 05 la vi du), sub3 17-26 (moi cap
phu nhau hoac khong giao nhau), sub4 27-36 (tong n <= 5000), sub5 37-50.
Kieu doan: ngan, dai, tron, dau mut cham nhau (doan dong nen [1,2] va [2,3] giao nhau), trung hoan toan,
long nhau theo cay, day dac lech ve ben trai hoac ben phai (nhom diem dau hoac nhom diem sau co it hon n/2
doan, bat loi giai chi xet mot nua), toa do toi 10^9. m luon chan: sinh n - 2 doan, them 2 doan cuoi
(hai doan giong nhau o xa ben phai neu m le, hai ban sao cua mot doan co san neu m chan). Seed co dinh."""
import random, sys, os

OUT = sys.argv[1]
rng = random.Random(20261225)
X = 10 ** 9

def mis(v):
    last = -1; c = 0
    for l, r in sorted(v, key=lambda p: p[1]):
        if l > last: last = r; c += 1
    return c

def laminar_ok(v):
    st = []
    for l, r in sorted(v, key=lambda p: (p[0], -p[1])):
        while st and st[-1][1] < l: st.pop()
        if st and r > st[-1][1]: return False
        st.append((l, r))
    return True

def disjoint_ok(v):
    s = sorted(v)
    return all(s[i][1] < s[i + 1][0] for i in range(len(s) - 1))

def fix_even(v):
    """v co n - 2 doan; them 2 doan de m chan, giu tinh chat long nhau / roi nhau neu co."""
    if not v: return disjoint(2, 100)
    if mis(v) % 2:
        hi = max(r for _, r in v); assert hi + 2 <= X
        v = v + [(hi + 1, hi + 2)] * 2
    else:
        v = v + [rng.choice(v)] * 2
    return v

def check(sub, sets):
    assert 1 <= len(sets) <= 50000
    tot = sum(len(v) for v in sets); assert tot <= 100000
    for v in sets:
        n = len(v); assert n % 2 == 0 and 2 <= n <= 100000
        assert all(1 <= l < r <= X for l, r in v)
        assert mis(v) % 2 == 0
        if sub == 1: assert disjoint_ok(v)
        if sub == 3: assert laminar_ok(v)
    if sub == 2: assert tot <= 30
    if sub == 4: assert tot <= 5000

idx = 0
def w(sub, sets):
    global idx; idx += 1
    sets = [rng.sample(v, len(v)) for v in sets]          # xao thu tu (chi so) trong moi bo
    check(sub, sets)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, f"{idx:02d}.inp"), "w") as f:
        f.write(f"{len(sets)}\n")
        for v in sets: f.write(f"{len(v)}\n" + "".join(f"{l} {r}\n" for l, r in v))

# ---------------------------------------------------------------- kieu doan
def rand_iv(k, span, lens):
    """k doan trong [1, span]; do dai lay tu ham lens()."""
    v = []
    for _ in range(k):
        ln = max(1, min(span - 1, lens()))
        l = rng.randint(1, span - ln); v.append((l, l + ln))
    return v

def short(span): return lambda: rng.randint(1, max(1, span // 50))
def long_(span): return lambda: rng.randint(span // 4, span // 2)
def mixed(span): return lambda: rng.choice([rng.randint(1, 3), rng.randint(1, max(1, span // 100)), rng.randint(1, max(1, span // 3))])
def expo(span): return lambda: int(min(span - 1, rng.expovariate(1 / max(1, span / 200))) + 1)

def gen(k, span, lens): return disjoint(2, max(4, span)) if k == 2 else fix_even(rand_iv(k - 2, span, lens))

def disjoint(k, span):
    """k doan doi mot roi nhau (k chan), co cap chi cach nhau 1."""
    pts = sorted(rng.sample(range(1, span + 1), 2 * k))
    return [(pts[2 * i], pts[2 * i + 1]) for i in range(k)]

def touching_chain(k, start=1, step=1):
    """[s, s+1], [s+1, s+2], ...: lien tiep cham dau mut, doi mot ke nhau giao nhau."""
    return fix_even([(start + i * step, start + (i + 1) * step) for i in range(k - 2)])

def lopsided(k, span, side):
    """Mot ben: vai cum, moi cum nhieu doan cung chua mot diem (nhieu doan, it diem). Ben kia: nhieu doan
    nho roi nhau (it doan, nhieu diem). Nhom chua cac cum co hon n/2 doan; nhom kia it hon.
    side = "left": cum o ben trai (nhom 1 lon), "right": cum o ben phai (nhom 2 lon)."""
    k -= 2
    singles = max(2, k // 4); clusters = max(1, k // 400); rest = k - singles
    half = span // 2
    a = []
    for c in range(clusters):                                     # cum c quanh diem p_c
        p = (c + 1) * half // (clusters + 1)
        for _ in range(rest // clusters + (1 if c < rest % clusters else 0)):
            a.append((max(1, p - rng.randint(0, half // (2 * clusters + 2))), p + 1 + rng.randint(0, half // (2 * clusters + 2))))
    gap = max(2, half // (singles + 1))
    b = [(half + 1 + i * gap, half + 1 + i * gap + rng.randint(1, max(1, gap - 1))) for i in range(singles)]
    if side == "right":
        a = [(span + 1 - r, span + 1 - l) for l, r in a]; b = [(span + 1 - r, span + 1 - l) for l, r in b]
    return fix_even(a + b)

def dense_cluster(k, span):
    """Mot cum doan dai phu nhau o giua va cac doan nho roi nhau hai ben."""
    mid = span // 2; c = k // 2
    a = [(rng.randint(mid - span // 8, mid - 1), rng.randint(mid + 1, mid + span // 8)) for _ in range(c)]
    sm = rand_iv(k - 2 - c, span, short(span))
    return fix_even(a + sm)

def dupes(k, span):
    base = rand_iv(max(1, k // 10), span, mixed(span))
    return fix_even([rng.choice(base) for _ in range(k - 2)])

def laminar(k, shape, heavy_dupes=False):
    """k - 2 doan long nhau theo mot rung cay (hinh dang shape), them 2 doan cho m chan."""
    k -= 2
    par = [-1] * k
    for i in range(1, k):
        if shape == "random": par[i] = rng.randrange(-1, i)
        elif shape == "path": par[i] = i - 1 if rng.random() < .95 else -1
        elif shape == "star": par[i] = 0 if rng.random() < .9 else -1
        elif shape == "binary": par[i] = (i - 1) // 2
        elif shape == "caterpillar": par[i] = i - 1 if i % 2 else (i - 2 if i >= 2 else -1)
        elif shape == "forest": par[i] = rng.randrange(-1, i) if rng.random() < .5 else -1
    ch = [[] for _ in range(k)]; roots = []
    for i in range(k): (ch[par[i]] if par[i] >= 0 else roots).append(i)
    l = [0] * k; r = [0] * k; t = 0
    # duyet DFS khong de quy: vao = t, ra = t; dem them khoang trong ngau nhien
    order = []; stack = [(x, 0) for x in reversed(roots)]
    while stack:
        u, st = stack.pop()
        if st == 0:
            t += rng.randint(1, 3); l[u] = t
            stack.append((u, 1))
            for c in reversed(ch[u]): stack.append((c, 0))
        else:
            t += rng.randint(1, 3); r[u] = t
    v = []
    for u in range(k):
        lu, ru = l[u], r[u]
        if par[u] >= 0 and rng.random() < .15:                       # dung chung dau mut voi cha
            p = par[u]
            if ch[p] and ch[p][0] == u: lu = l[p]
            elif ch[p] and ch[p][-1] == u: ru = r[p]
        v.append((lu, ru))
    if heavy_dupes or rng.random() < .3:                              # vai doan trung nhau (phu lan nhau)
        for _ in range(k // 5 if heavy_dupes else k // 50):
            i = rng.randrange(k); j = rng.randrange(k); v[j] = v[i]
    sc = rng.choice([1, 1, 7, 1000])
    v = [(a * sc, b * sc) for a, b in v]
    return fix_even(v)

def many(total, sizes, make):
    sets = []; tot = 0
    while True:
        k = rng.choice(sizes)
        if tot + k > total or len(sets) >= 50000: break
        sets.append(make(k)); tot += k
    return sets

# ---------------------------------------------------------------- sub1 01-04: roi nhau
w(1, [disjoint(2, 10), disjoint(4, 8), disjoint(6, 100)])
w(1, [disjoint(100000, X)])
w(1, many(100000, [2, 4, 6], lambda k: disjoint(k, rng.choice([2 * k, 10 * k, X]))))
w(1, [disjoint(50000, 100000), disjoint(50000, X)])
# ---------------------------------------------------------------- sub2 05-16: tong n <= 30
os.makedirs(os.path.join(OUT, "sub2"), exist_ok=True)
SAMPLE = "2\n8\n12 14\n1 3\n2 4\n1 10\n5 6\n7 9\n8 10\n11 13\n6\n1 2\n2 4\n1 2\n1 4\n5 7\n6 8\n"
open(os.path.join(OUT, "sub2", "05.inp"), "w").write(SAMPLE); idx = 5
w(2, many(30, [2], lambda k: gen(k, rng.choice([3, 4, 6]), short(6))))
w(2, [touching_chain(30)])
w(2, [gen(30, 40, mixed(40))])
w(2, [gen(30, 1000, long_(1000))])
w(2, [lopsided(30, 200, "left")])
w(2, [lopsided(30, 200, "right")])
w(2, [dupes(14, 20), touching_chain(16, 5, 3)])
w(2, many(30, [4, 6], lambda k: gen(k, 12, expo(12))))
w(2, [dense_cluster(30, 100)])
w(2, [laminar(30, "random")])
w(2, many(30, [8, 10, 12], lambda k: gen(k, rng.choice([10, 30, X]), mixed(30))))
# ---------------------------------------------------------------- sub3 17-26: long nhau hoac roi nhau
for shape in ["random", "path", "star", "binary", "caterpillar", "forest"]:
    w(3, [laminar(100000, shape)])
w(3, many(100000, [2, 4, 6, 8], lambda k: laminar(k, "random") if k > 2 else disjoint(2, 10)))
w(3, many(100000, [100, 1000, 5000], lambda k: laminar(k, rng.choice(["random", "path", "forest"]))))
w(3, [laminar(100000, "random", heavy_dupes=True)])
w(3, [laminar(50000, "forest"), laminar(50000, "path")])
# ---------------------------------------------------------------- sub4 27-36: tong n <= 5000
w(4, [gen(5000, X, mixed(X))])
w(4, [gen(5000, 2000, short(2000))])
w(4, [gen(5000, 10000, long_(10000))])
w(4, [touching_chain(5000)])
w(4, [lopsided(5000, 100000, "left")])
w(4, [lopsided(5000, 100000, "right")])
w(4, [dense_cluster(5000, 50000)])
w(4, [dupes(5000, 3000)])
w(4, many(5000, [2, 4, 10, 30], lambda k: gen(k, rng.choice([5, 50, 5000]), mixed(50))))
w(4, [laminar(2500, "random"), gen(2500, 3000, expo(3000))])
# ---------------------------------------------------------------- sub5 37-50
w(5, [gen(100000, X, mixed(X))])
w(5, [gen(100000, X, short(X))])
w(5, [gen(100000, 200000, short(200000))])
w(5, [gen(100000, X, long_(X))])
w(5, [gen(100000, 1000000, expo(1000000))])
w(5, [touching_chain(100000)])
w(5, [touching_chain(100000, 5, 9999)])
w(5, [lopsided(100000, X, "left")])
w(5, [lopsided(100000, X, "right")])
w(5, [dense_cluster(100000, X)])
w(5, [dupes(100000, 50000)])
w(5, many(100000, [2], lambda k: gen(k, rng.choice([3, 5, X]), mixed(5))))
w(5, many(100000, [10, 100, 1000, 10000], lambda k: rng.choice([gen(k, 10 * k, mixed(10 * k)), lopsided(k, 100 * k, rng.choice(["left", "right"])), touching_chain(k)])))
w(5, [laminar(50000, "random"), gen(50000, 100000, mixed(100000))])
assert idx == 50, idx
print("50 test")
