"""Sinh 50 test cho AMUSEPARK vao tests/subK/NN.inp. Chay: python3 -I gen_tests.py <thu muc ra>

Do thi: ngau nhien nhieu mat do, day du, rong, cay, chu trinh, hai phia day du, sao, cac clique roi nhau, luoi.
Huong moi mang chon ngau nhien. Seed co dinh.
Sub1 01-10 (n <= 6, test 01, 02 la vi du), sub2 11-22 (n <= 10), sub3 23-35 (n <= 15), sub4 36-50 (n <= 18)."""
import random, sys, os

OUT = sys.argv[1]
rng = random.Random(20261223)
LIM = {1: 6, 2: 10, 3: 15, 4: 18}

def write(sub, idx, n, es, keep_order=False):
    assert 1 <= n <= LIM[sub] and len(es) <= n * (n - 1) // 2
    assert len({(min(a, b), max(a, b)) for a, b in es}) == len(es) and all(1 <= a <= n and 1 <= b <= n and a != b for a, b in es)
    if not keep_order:
        perm = list(range(1, n + 1)); rng.shuffle(perm)
        es = [(perm[a - 1], perm[b - 1]) if rng.random() < .5 else (perm[b - 1], perm[a - 1]) for a, b in es]
        rng.shuffle(es)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, f"{idx:02d}.inp"), "w") as f:
        f.write(f"{n} {len(es)}\n" + "".join(f"{a} {b}\n" for a, b in es))

def rand_g(n, p): return [(i, j) for i in range(1, n + 1) for j in range(i + 1, n + 1) if rng.random() < p]
def complete(n): return rand_g(n, 1.1)
def tree(n): return [(i, rng.randint(1, i - 1)) for i in range(2, n + 1)]
def cycle(n): return [(i, i % n + 1) for i in range(1, n + 1)] if n >= 3 else tree(n)
def bip(a, b): return [(i, a + j) for i in range(1, a + 1) for j in range(1, b + 1)]
def star(n): return [(1, i) for i in range(2, n + 1)]
def cliques(sizes):
    es, o = [], 0
    for s in sizes:
        es += [(o + i, o + j) for i in range(1, s + 1) for j in range(i + 1, s + 1)]; o += s
    return es
def grid(r, c):
    v = lambda i, j: i * c + j + 1
    return [(v(i, j), v(i, j + 1)) for i in range(r) for j in range(c - 1)] + [(v(i, j), v(i + 1, j)) for i in range(r - 1) for j in range(c)]

idx = 0
def w(sub, n, es, keep=False):
    global idx; idx += 1; write(sub, idx, n, es, keep)

# sub1 01-10
w(1, 2, [(1, 2)], True)
w(1, 3, [(1, 2), (2, 3), (1, 3)], True)
w(1, 1, [])
w(1, 6, [])
w(1, 6, complete(6))
w(1, 6, rand_g(6, .5))
w(1, 5, cycle(5))
w(1, 6, bip(3, 3))
w(1, 6, tree(6))
w(1, 4, rand_g(4, .7))
# sub2 11-22
w(2, 10, complete(10))
w(2, 10, [])
w(2, 10, rand_g(10, .3))
w(2, 10, rand_g(10, .5))
w(2, 10, rand_g(10, .8))
w(2, 10, tree(10))
w(2, 10, cycle(10))
w(2, 10, bip(5, 5))
w(2, 10, star(10))
w(2, 10, cliques([4, 3, 3]))
w(2, 9, grid(3, 3))
w(2, 8, rand_g(8, .6))
# sub3 23-35
w(3, 15, complete(15))
w(3, 15, [(1, 2)])
w(3, 15, rand_g(15, .2))
w(3, 15, rand_g(15, .4))
w(3, 15, rand_g(15, .6))
w(3, 15, rand_g(15, .9))
w(3, 15, tree(15))
w(3, 15, cycle(15))
w(3, 15, bip(7, 8))
w(3, 15, cliques([5, 5, 5]))
w(3, 15, grid(3, 5))
w(3, 14, rand_g(14, .5))
w(3, 13, star(13))
# sub4 36-50
w(4, 18, complete(18))
w(4, 18, [])
w(4, 18, [(1, 2)])
w(4, 18, rand_g(18, .1))
w(4, 18, rand_g(18, .25))
w(4, 18, rand_g(18, .5))
w(4, 18, rand_g(18, .75))
w(4, 18, rand_g(18, .95))
w(4, 18, tree(18))
w(4, 18, cycle(18))
w(4, 18, bip(9, 9))
w(4, 18, cliques([6, 6, 6]))
w(4, 18, grid(3, 6))
w(4, 18, star(18))
w(4, 17, rand_g(17, .5))
assert idx == 50, idx
print("50 test")
