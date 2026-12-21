"""Sinh 50 test cho MAJVOTE vao tests/subK/NN.inp. Chay: python3 -I gen_tests.py <thu muc ra>

Sub1 01-08 (N, M <= 15, test 01 la vi du), sub2 09-14 (N <= 20, M <= 40), sub3 15-30 (N, M <= 200),
sub4 31-50 (N <= 4000, M <= 1000).
Kieu y kien: ngau nhien (nhieu ty le thich), it xau khac nhau (nhieu ban trung y kien), chung tien to dai roi
moi tach o cuoi, cay can bang (moi lan re hai nhanh bang nhau: luat hoa quyet dinh), cay hinh sau buom
(caterpillar), cum quanh vai xau goc. MOD gom so nguyen to nho hon N (bat loi dung nghich dao giai thua),
MOD = 2, 3 va cac so lon. Seed co dinh."""
import random, sys, os

OUT = sys.argv[1]
rng = random.Random(20261226)
LIM = {1: (15, 15), 2: (20, 40), 3: (200, 200), 4: (4000, 1000)}

def is_prime(p):
    if p < 2: return False
    i = 2
    while i * i <= p:
        if p % i == 0: return False
        i += 1
    return True

def prime_near(x):
    while not is_prime(x): x -= 1
    return x

idx = 0
def w(sub, rows, mod):
    global idx; idx += 1
    n = len(rows); m = len(rows[0])
    assert 1 <= n <= LIM[sub][0] and 1 <= m <= LIM[sub][1] and all(len(x) == m and set(x) <= {"0", "1"} for x in rows)
    assert 2 <= mod <= 10 ** 9 + 7 and is_prime(mod)
    rows = rows[:]; rng.shuffle(rows)
    d = os.path.join(OUT, f"sub{sub}"); os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, f"{idx:02d}.inp"), "w") as f:
        f.write(f"{n} {m} {mod}\n" + "\n".join(rows) + "\n")

def rnd(m, p=.5): return "".join("1" if rng.random() < p else "0" for _ in range(m))
def random_rows(n, m, p=None): return [rnd(m, rng.random() if p is None else p) for _ in range(n)]
def few_distinct(n, m, k): base = [rnd(m) for _ in range(k)]; return [rng.choice(base) for _ in range(n)]
def same_prefix(n, m, tail):
    pre = rnd(m)
    return [pre[:m - tail] + rnd(tail) for _ in range(n)]
def balanced(n, m):
    """Cac xau la bieu dien nhi phan cua chi so (dem nguoc len), moi nut re co hai nhanh gan bang nhau."""
    b = max(1, (n - 1).bit_length()); assert b <= m
    suf = rnd(m - b)
    return [format(i, f"0{b}b") + suf for i in range(n)]
def caterpillar(n, m, flip=False):
    """Ban thu i: i % m ky tu 1 roi mot ky tu 0 (sau buom): duong re dai, moi nhanh phu nho."""
    rows = []
    for i in range(n):
        k = i % m; x = "1" * k + ("0" if k < m else "") + rnd(m - k - 1, .5)
        x = x[:m]
        if flip: x = "".join("1" if c == "0" else "0" for c in x)
        rows.append(x)
    return rows
def clusters(n, m, k, flips):
    base = [rnd(m) for _ in range(k)]; rows = []
    for _ in range(n):
        x = list(rng.choice(base))
        for _ in range(rng.randint(0, flips)):
            j = rng.randrange(m); x[j] = "1" if x[j] == "0" else "0"
        rows.append("".join(x))
    return rows
def ties(n, m):
    """Hai nhom bang nhau re o cot dau, moi nhom lai chia doi bang nhau...: luat hoa xay ra nhieu lan."""
    rows = []
    depth = min(m, max(1, (n - 1).bit_length()))
    for i in range(n):
        rows.append(format(i % (1 << depth), f"0{depth}b")[::-1] + "1" * (m - depth))
    return rows

BIG = [10 ** 9 + 7, 998244353, 999999937, prime_near(10 ** 9)]
SMALL = [2, 3, 5, 7, 13]

# sub1 01-08
d = os.path.join(OUT, "sub1"); os.makedirs(d, exist_ok=True)
open(os.path.join(d, "01.inp"), "w").write("3 2 11\n10\n11\n10\n"); idx = 1
w(1, ["1"], 2)
w(1, random_rows(15, 15), BIG[0])
w(1, few_distinct(15, 15, 2), 3)
w(1, balanced(15, 15), 13)
w(1, ties(8, 3), 998244353)
w(1, ["0" * 15] * 15, 7)
w(1, caterpillar(15, 15), 11)
# sub2 09-14
w(2, random_rows(20, 40), BIG[1])
w(2, same_prefix(20, 40, 5), 17)
w(2, balanced(16, 40), 2)
w(2, clusters(20, 40, 3, 2), BIG[0])
w(2, ties(20, 40), 19)
w(2, few_distinct(20, 1, 2), 5)
# sub3 15-30
w(3, random_rows(200, 200), BIG[0])
w(3, random_rows(200, 200, .9), BIG[2])
w(3, random_rows(200, 200, .1), 197)
w(3, few_distinct(200, 200, 3), 199)
w(3, few_distinct(200, 200, 30), BIG[1])
w(3, same_prefix(200, 200, 8), 3)
w(3, balanced(200, 200), 101)
w(3, balanced(128, 200), BIG[0])
w(3, ties(200, 200), 2)
w(3, caterpillar(200, 200), BIG[3])
w(3, caterpillar(200, 40, flip=True), 193)
w(3, clusters(200, 200, 4, 3), 191)
w(3, ["1" * 200] * 200, BIG[0])
w(3, clusters(199, 150, 10, 1), 7)
w(3, random_rows(1, 200), 2)
w(3, same_prefix(200, 200, 1), BIG[1])
# sub4 31-50 (giu tong dung luong vua phai: moi test toi da khoang 4 MB)
w(4, random_rows(4000, 1000), BIG[0])
w(4, random_rows(4000, 1000, .8), prime_near(3999))
w(4, few_distinct(4000, 1000, 5), BIG[1])
w(4, same_prefix(4000, 1000, 12), 2)
w(4, balanced(4000, 1000), BIG[2])
w(4, ties(4000, 1000), BIG[0])
w(4, caterpillar(4000, 1000), 3)
w(4, clusters(4000, 1000, 8, 3), prime_near(2000))
w(4, balanced(4096 - 96, 300), 1009)
w(4, caterpillar(4000, 300, flip=True), BIG[3])
w(4, few_distinct(4000, 300, 200), 5)
w(4, random_rows(4000, 300, .3), BIG[0])
w(4, same_prefix(4000, 300, 300), prime_near(4000))
w(4, random_rows(2000, 1000), 13)
w(4, clusters(2000, 1000, 40, 5), BIG[1])
w(4, ["1" * 1000] * 2000, BIG[0])
w(4, ties(2000, 1000), 3)
w(4, random_rows(4000, 50), 4001)
w(4, few_distinct(4000, 50, 2), 2)
w(4, ties(4000, 12), BIG[1])
assert idx == 50, idx
print("50 test")
