"""Sinh 50 test cho SWLIGHTS vao tests/subK/NN.inp. Chay: python3 -I gen_tests.py <thu muc ra>

Bo YES sinh tu mot thu tu su kien ngau nhien (xem SWLIGHTS.cpp), bo NO bang cach tao chu trinh rang buoc
(hoac mot hanh lang hai dau cung trang thai nhung den sai). Seed co dinh.
Sub1 01-08, sub2 09-18, sub3 19-30, sub4 31-38, sub5 39-50. Test 01 la vi du trong de."""
import random, sys, os

OUT = sys.argv[1]
rng = random.Random(20261221)
SAMPLE = """5
4 4
1 2 0
2 3 1
3 4 0
2 4 1
0 1 0 0
4 4
1 2 0
2 3 1
3 4 0
4 1 1
0 1 0 1
1 0
1
1 0
0
2 1
1 2 0
0 0
"""

def check(sets, sub):
    N = sum(n for n, *_ in sets); M = sum(len(e) for _, e, _, _ in sets)
    assert 1 <= len(sets) <= 50000 and N <= 10**5 and M <= 2 * 10**5
    for n, es, c, d in sets:
        assert 1 <= n <= 10**5 and len(es) == len(c) and len(d) == n
        seen = set()
        for a, b in es:
            assert 1 <= a <= n and 1 <= b <= n and a != b
            k = (min(a, b), max(a, b)); assert k not in seen; seen.add(k)
    if sub <= 2: assert N <= 2000 and M <= 2000
    if sub == 1: assert all(n + len(es) <= 14 for n, es, _, _ in sets)
    if sub == 3:
        for n, es, c, d in sets:
            cyc = len(es) == n >= 3 and all((a, b) == (i + 1, (i + 1) % n + 1) for i, (a, b) in enumerate(es))
            tree = len(es) == n - 1 and connected(n, es)
            assert cyc or tree
    if sub == 4:
        for n, es, c, d in sets:
            assert all(x == 1 for x in c) or all(d[a - 1] == x and a < b for (a, b), x in zip(es, c))

def connected(n, es):
    p = list(range(n + 1))
    def f(x):
        while p[x] != x: p[x] = p[p[x]]; x = p[x]
        return x
    for a, b in es: p[f(a)] = f(b)
    return len({f(i) for i in range(1, n + 1)}) == 1

def write(sub, idx, sets):
    check(sets, sub)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    lines = [str(len(sets))]
    for n, es, c, dd in sets:
        lines.append(f"{n} {len(es)}")
        lines += [f"{a} {b} {x}" for (a, b), x in zip(es, c)]
        lines.append(" ".join(map(str, dd)))
    with open(os.path.join(d, f"{idx:02d}.inp"), "w") as f: f.write("\n".join(lines) + "\n")

# ---------------------------------------------------------------- do thi
def random_graph(n, m):
    m = min(m, n * (n - 1) // 2); es = set()
    if m > n * (n - 1) // 4:
        allp = [(i, j) for i in range(1, n + 1) for j in range(i + 1, n + 1)]; es = set(rng.sample(allp, m))
    else:
        while len(es) < m:
            a, b = rng.randint(1, n), rng.randint(1, n)
            if a != b: es.add((min(a, b), max(a, b)))
    es = [(a, b) if rng.random() < .5 else (b, a) for a, b in es]; rng.shuffle(es); return es

def random_tree(n, shape="random"):
    perm = list(range(1, n + 1)); rng.shuffle(perm); es = []
    for i in range(1, n):
        if shape == "path": p = i - 1
        elif shape == "star": p = 0
        elif shape == "caterpillar": p = i - 1 if i % 3 else max(0, i - 2)
        elif shape == "deep": p = max(0, i - rng.randint(1, 3))
        else: p = rng.randrange(i)
        es.append((perm[i], perm[p]) if rng.random() < .5 else (perm[p], perm[i]))
    rng.shuffle(es); return es

def cycle_edges(n): return [(i, i % n + 1) for i in range(1, n + 1)]

# ---------------------------------------------------------------- gan d, c
def make_yes(n, es, p_on=None):
    p_on = rng.choice([0.3, 0.5, 0.7]) if p_on is None else p_on
    d = [1 if rng.random() < p_on else 0 for _ in range(n)]
    pos = list(range(n)); rng.shuffle(pos)  # thu tu su kien: pos[v-1]
    c = []
    for a, b in es:
        if d[a - 1] == d[b - 1]: c.append(d[a - 1])
        else:
            u, z = (a, b) if d[a - 1] else (b, a)
            c.append(1 if pos[u - 1] < pos[z - 1] else 0)
    return c, d

def solvable(n, es, c, d):
    adj = [[] for _ in range(n + 1)]; indeg = [0] * (n + 1)
    for (a, b), x in zip(es, c):
        if d[a - 1] == d[b - 1]:
            if x != d[a - 1]: return False
            continue
        u, z = (a, b) if d[a - 1] else (b, a)
        s, t = (u, z) if x else (z, u); adj[s].append(t); indeg[t] += 1
    q = [v for v in range(1, n + 1) if not indeg[v]]
    for v in q:
        for w in adj[v]:
            indeg[w] -= 1
            if not indeg[w]: q.append(w)
    return len(q) == n

def make_no(n, es, how="cycle"):
    """Tao bo NO. cycle: lat den mot hanh lang lech de tao chu trinh rang buoc (thu nhieu lan)."""
    if how == "cycle" and len(es) < n:  # rung: khong the co chu trinh, dung cach "same"
        how = "same"
    for _ in range(20):
        c, d = make_yes(n, es)
        cross = [i for i, (a, b) in enumerate(es) if d[a - 1] != d[b - 1]]
        same = [i for i, (a, b) in enumerate(es) if d[a - 1] == d[b - 1]]
        if how == "same" and same:
            i = rng.choice(same); c[i] ^= 1; return c, d
        if how == "cycle" and cross:
            for _ in range(10):
                i = rng.choice(cross); c[i] ^= 1
                if not solvable(n, es, c, d): return c, d
                c[i] ^= 1
    return None

def alt_cycle_no(n, back=False):
    """Chu trinh chan xen ke bat/tat, hanh lang lech xen ke 1, 0 theo chieu di: luon NO (nhu bo thu hai cua vi du)."""
    es = cycle_edges(n); d = [i % 2 for i in range(n)]  # d1 = 0, d2 = 1, ...
    # hanh lang (i, i+1): neu i tat (z), i+1 bat (u): c = 0 -> F_i < G_{i+1}; neu i bat, i+1 tat: c = 1 -> G_i < F_{i+1}
    # back: dao het -> chu trinh rang buoc di nguoc chieu
    c = [(0 if d[a - 1] == 0 else 1) ^ back for a, b in es]
    assert not solvable(n, es, c, d)
    return (n, es, c, d)

def plant_no(n, m, L):
    """Bo NO: do thi ngau nhien n dinh m canh, cai san chu trinh rang buoc u1 -> z1 -> u2 -> ... -> u1 (L canh);
    cac hanh lang con lai gan theo mot thu tu su kien nen chi chu trinh cai san gay mau thuan."""
    k = L // 2; assert k >= 2 and m >= 2 * k and n >= 2 * k
    p_on = rng.choice([0.3, 0.5, 0.7])
    d = [1 if rng.random() < p_on else 0 for _ in range(n)]
    U = [v for v in range(1, n + 1) if d[v - 1]]; Z = [v for v in range(1, n + 1) if not d[v - 1]]
    while len(U) < k: v = Z.pop(rng.randrange(len(Z))); d[v - 1] = 1; U.append(v)
    while len(Z) < k: v = U.pop(rng.randrange(len(U))); d[v - 1] = 0; Z.append(v)
    us, zs = rng.sample(U, k), rng.sample(Z, k)
    edges = []
    for i in range(k): edges += [(us[i], zs[i], 1), (zs[i], us[(i + 1) % k], 0)]
    keys = {(min(a, b), max(a, b)) for a, b, _ in edges}
    pos = list(range(n)); rng.shuffle(pos)
    while len(edges) < m:
        a, b = rng.randint(1, n), rng.randint(1, n)
        if a == b or (min(a, b), max(a, b)) in keys: continue
        keys.add((min(a, b), max(a, b)))
        if d[a - 1] == d[b - 1]: x = d[a - 1]
        else:
            u, z = (a, b) if d[a - 1] else (b, a); x = 1 if pos[u - 1] < pos[z - 1] else 0
        edges.append((a, b, x))
    rng.shuffle(edges)
    edges = [(b, a, x) if rng.random() < .5 else (a, b, x) for a, b, x in edges]
    es = [(a, b) for a, b, _ in edges]; c = [x for _, _, x in edges]
    assert not solvable(n, es, c, d)
    return (n, es, c, d)

def dataset(n, es, want):
    if want == "yes": c, d = make_yes(n, es); return (n, es, c, d)
    r = make_no(n, es, want)
    if r is None: c, d = make_yes(n, es); return (n, es, c, d)
    return (n, es, r[0], r[1])

def many_small(total_n, total_m, maxnm, k):
    sets = []; N = M = 0
    while len(sets) < k:
        n = rng.randint(1, min(8, maxnm))
        m = rng.randint(0, min(n * (n - 1) // 2, maxnm - n))
        if N + n > total_n or M + m > total_m: break
        es = random_graph(n, m); sets.append(dataset(n, es, rng.choice(["yes", "yes", "cycle", "same"])))
        N += n; M += m
    return sets

idx = 0
def nxt(): global idx; idx += 1; return idx

# ---- sub1 (01-08): moi bo n + m <= 14
def w1(sets): write(1, nxt(), sets)
d = os.path.join(OUT, "sub1"); os.makedirs(d, exist_ok=True)
open(os.path.join(d, "01.inp"), "w").write(SAMPLE); idx = 1
w1([(1, [], [], [0]), (1, [], [], [1]), (2, [(1, 2)], [1], [1, 1]), (2, [(2, 1)], [0], [1, 1]), (2, [(1, 2)], [1], [0, 1]), (2, [(1, 2)], [0], [1, 0]),
    alt_cycle_no(4), (3, [(1, 2), (2, 3), (3, 1)], [1, 0, 0], [1, 0, 0])])
for k in [30, 60, 120, 140, 160, 200]: w1(many_small(2000, 2000, 14, k))

# ---- sub2 (09-18): N, M <= 2000
def w2(sets): write(2, nxt(), sets)
w2([dataset(2000, random_graph(2000, 2000), "yes")])
w2([plant_no(2000, 2000, 400)])
w2([dataset(63, random_graph(63, 1953), "yes")])                  # do thi day du
w2([dataset(63, random_graph(63, 1953), "cycle")])
w2([dataset(500, random_graph(500, 500), "yes"), plant_no(500, 500, 60), dataset(500, random_graph(500, 500), "same"), plant_no(500, 500, 4)])
w2([alt_cycle_no(1000), dataset(1000, random_graph(1000, 1000), "yes")])
w2([dataset(100, random_graph(100, 100), "yes") if i % 2 else plant_no(100, 100, rng.choice([4, 6, 10, 30, 100])) for i in range(20)])
w2([dataset(2000, random_tree(2000, "random"), "yes")])
w2([dataset(400, random_graph(400, 400), "yes") for _ in range(5)])
w2(many_small(2000, 2000, 40, 400))

# ---- sub3 (19-30): cay hoac chu trinh don
def w3(sets): write(3, nxt(), sets)
for shape, n in [("random", 100000), ("path", 50000), ("star", 50000), ("caterpillar", 50000), ("deep", 100000)]: w3([dataset(n, random_tree(n, shape), "yes")])
w3([dataset(50000, random_tree(50000), "same")])
w3([dataset(60000, cycle_edges(60000), "yes")])
w3([alt_cycle_no(50000, back=True)])
w3([alt_cycle_no(100000)])
w3([dataset(n, cycle_edges(n), rng.choice(["yes", "cycle"])) if n >= 3 else dataset(n, random_tree(n), "yes") for n in [rng.randint(1, 6) for _ in range(20000)]])
w3([dataset(1000, cycle_edges(1000) if i % 2 else random_tree(1000), rng.choice(["yes", "cycle", "same"])) for i in range(100)])
w3([dataset(3, cycle_edges(3), rng.choice(["yes", "cycle"])) for _ in range(33333)])

# ---- sub4 (31-38): (a) moi c = 1, hoac (b) d[a] = c va a < b
def all_one(n, es, bad):
    d = [1 if rng.random() < .5 else 0 for _ in range(n)]
    if not bad:  # khong co hanh lang hai dau deu tat
        for a, b in es:
            if not d[a - 1] and not d[b - 1]: d[rng.choice([a, b]) - 1] = 1
    return (n, es, [1] * len(es), d)
def follow_a(n, es):
    es = [(min(a, b), max(a, b)) for a, b in es]
    d = [1 if rng.random() < .5 else 0 for _ in range(n)]
    return (n, es, [d[a - 1] for a, b in es], d)
def w4(sets): write(4, nxt(), sets)
w4([all_one(100000, random_graph(100000, 200000), False)])
w4([all_one(100000, random_graph(100000, 200000), True)])
w4([all_one(n, random_graph(n, 2 * n), rng.random() < .5) for n in [1000] * 50])
w4([follow_a(100000, random_graph(100000, 200000))])
w4([follow_a(1000, random_graph(1000, 2000)) for _ in range(50)])
w4([all_one(50000, random_tree(50000), False), follow_a(50000, random_graph(50000, 150000))])
w4([all_one(5, random_graph(5, 6), rng.random() < .5) if i % 2 else follow_a(5, random_graph(5, 6)) for i in range(20000)])
w4([follow_a(60000, cycle_edges(60000))])

# ---- sub5 (39-50): khong rang buoc them
def w5(sets): write(5, nxt(), sets)
w5([dataset(100000, random_graph(100000, 200000), "yes")])
w5([plant_no(100000, 200000, 60000)])
w5([dataset(100000, random_graph(100000, 200000), "same")])
w5([dataset(450, random_graph(450, 100000), "yes")])              # gan day du
w5([dataset(450, random_graph(450, 100000), "cycle")])
w5([dataset(10000, random_graph(10000, 20000), "yes") if i % 2 else plant_no(10000, 20000, rng.choice([4, 8, 50, 1000, 10000])) for i in range(5)])
w5([dataset(100000, random_graph(100000, 100000), "yes")])
w5([plant_no(100000, 150000, 4)])
w5([dataset(20, random_graph(20, 40), rng.choice(["yes", "yes", "cycle", "same"])) for _ in range(5000)])
w5([dataset(2, random_graph(2, 1), rng.choice(["yes", "cycle", "same"])) for _ in range(50000)])
w5([alt_cycle_no(50000), dataset(50000, random_graph(50000, 150000), "yes")])
w5([dataset(100000, random_graph(100000, 120000), "yes")])
assert idx == 50, idx
print("50 test")
