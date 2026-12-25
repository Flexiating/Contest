"""Sinh 50 test: python3 gen_tests.py tests. Sau do chay loi giai chinh de co file .out."""
import random, sys, pathlib
OUT = pathlib.Path(sys.argv[1]); random.seed(2026122501); pos = 0
FOOD = ("pho bun tra banhmi xoi che kem nem chao banhcuon bunbo bunrieu bunthit banhxeo banhkhot goicuon nemlui nemchua "
        "comtam comga miquang caolau hutieu banhcanh sinhto nuocmia trada trasua caphe banhbao banhgio banhran bokho "
        "phaluc ocluoc ngonuong khoainuong mucnuong ganuong chagio chaca laula oclen sua suachua tauhu").split()
def names(k):
    m = random.randrange(3)
    if m == 0 and k <= len(FOOD): return random.sample(FOOD, k)
    if m == 1:                                  # ten dai 19 ky tu, chi khac nhau hai ky tu cuoi
        pre = "".join(random.choice("ab") for _ in range(17)); return [pre + chr(97 + i // 26) + chr(97 + i % 26) for i in range(k)]
    s = set()                                   # ten la tien to cua nhau
    while len(s) < k: s.add("".join(random.choice("ab") for _ in range(random.randint(1, 19))))
    s = list(s); random.shuffle(s); return s
def emit(sub, a):
    global pos; pos += 1
    ids = sorted(set(a)); assert 2 <= len(ids) <= 50 and 2 <= len(a) <= [45, 120, 600, 2000, 2000][sub - 1] and (sub != 4 or len(ids) <= 10)
    nm = dict(zip(ids, names(len(ids)))) if pos > 1 else {i: i for i in ids}
    assert all(0 < len(x) < 20 and x.islower() for x in nm.values())
    d = OUT / f"sub{sub}"; d.mkdir(parents=True, exist_ok=True)
    (d / f"{pos:02d}.inp").write_text(f"{len(a)}\n" + "".join(nm[v] + "\n" for v in a))
def rnd(n, k):
    a = list(range(k)) + [random.randrange(k) for _ in range(n - k)]; random.shuffle(a); return a
def zipf(n, k, e=1.3):
    a = list(range(k)) + random.choices(range(k), [1 / (i + 1) ** e for i in range(k)], k=n - k); random.shuffle(a); return a
def two(n, k, L1, L2, common=2, decoys=3, gap=None):
    """Hai doan dai L1, L2 chua du loai, dat xa nhau; phan con lai chi co vai loai pho bien va cac doan nhu gan du loai."""
    ty = list(range(k)); random.shuffle(ty); c = ty[:common]
    a = [random.choice(c) for _ in range(n)]
    cut = max(1, min(k - 1, round(k * L1 / (L1 + L2)))); A, B = ty[:cut], ty[cut:]
    def seg(S, L):
        s = S + [random.choice(S) for _ in range(max(0, L - len(S)))]; random.shuffle(s)
        # hai dau doan phai la loai chi gap mot lan trong doan
        return s
    s1, s2 = seg(A, L1), seg(B, L2)
    room = n - len(s1) - len(s2); p = random.randint(0, room // 4) if gap is None else (room - gap) // 2
    q = random.randint(p + len(s1) + room // 2, n - len(s2)) if gap is None else p + len(s1) + gap
    for _ in range(decoys):                     # doan nhu: thieu dung mot loai cua A hoac B
        S = list(random.choice([A, B])); 
        if len(S) > 2: S.remove(random.choice(S))
        s = seg(S, len(S) + random.randint(0, 3))
        if n > len(s): t = random.randint(0, n - len(s)); a[t:t + len(s)] = s
    a[p:p + len(s1)] = s1; a[q:q + len(s2)] = s2
    return a if random.random() < .5 else a[::-1]
def blocks(n, k):                               # moi loai mot khoi lien tiep
    c = sorted(random.sample(range(1, n), k - 1)); b = [0] + c + [n]; o = list(range(k)); random.shuffle(o)
    return [o[i] for i in range(k) for _ in range(b[i + 1] - b[i])]
def rare(n, k, r):                              # k-1-r loai pho bien, r loai hiem moi loai xuat hien 1-3 lan
    a = [random.randrange(k - r) for _ in range(n)]
    for t in range(k - r, k):
        for _ in range(random.randint(1, 3)): a[random.randrange(n)] = t
    miss = [t for t in range(k) if t not in a]; free = random.sample(range(n), len(miss))
    for i, t in zip(free, miss): a[i] = t
    return a if len(set(a)) == k else rare(n, k, r)
def perm(n, k):                                 # noi cac hoan vi ngau nhien: rat nhieu doan gan toi uu
    a = []
    while len(a) < n: a += random.sample(range(k), k)
    return a[:n]
def inner(n, k):
    """Doan toi uu phai chua loai lap lai ben trong, tham lam 'dung khi gap loai cu' se sai."""
    x = list(range(2, k)); random.shuffle(x); h = max(1, len(x) // 2); a = [0] * n
    s1 = [v for t in x[:h] for v in (t, 1)][:-1]; s2 = [v for t in x[h:] for v in (t, 0)][:-1]
    p = random.randint(0, n // 5); q = n - len(s2) - random.randint(0, n // 5)
    a[p:p + len(s1)] = s1; a[q:q + len(s2)] = s2
    return a if len(set(a)) == k else a[:-1] + [1]

emit(1, "pho bun tra pho banhmi tra bun xoi banhmi pho".split())
emit(1, [0, 1]); emit(1, [0, 0, 0, 1, 0, 0]); emit(1, rnd(45, 45)); emit(1, two(45, 14, 7, 9)); emit(1, two(45, 20, 14, 10))
emit(1, inner(45, 14)); emit(1, perm(45, 9)); emit(1, rare(45, 12, 5)); emit(1, blocks(45, 8))
emit(2, two(120, 30, 18, 22)); emit(2, inner(120, 26)); emit(2, perm(120, 50)); emit(2, rnd(120, 50)); emit(2, rare(120, 20, 12))
emit(2, two(120, 50, 30, 35, 1, 0)); emit(2, zipf(120, 30)); emit(2, blocks(120, 50)); emit(2, two(119, 40, 4, 45)); emit(2, perm(120, 25))
emit(3, two(600, 50, 45, 60)); emit(3, inner(600, 50)); emit(3, perm(600, 50)); emit(3, rnd(600, 50)); emit(3, rare(600, 50, 30))
emit(3, two(600, 40, 150, 170, 3, 6)); emit(3, zipf(600, 50, 1.6)); emit(3, blocks(600, 50)); emit(3, two(600, 50, 3, 55, 2, 8)); emit(3, rare(599, 50, 47))
emit(4, two(2000, 10, 7, 9)); emit(4, inner(2000, 10)); emit(4, [0] * 1000 + [1] * 1000); emit(4, blocks(2000, 10)); emit(4, two(2000, 10, 400, 500, 1, 2))
emit(4, rare(2000, 10, 7)); emit(4, zipf(2000, 10, 4)); emit(4, two(1999, 9, 60, 2, 3, 5)); emit(4, [0] * 1999 + [1]); emit(4, rare(2000, 10, 4))
emit(5, two(2000, 50, 40, 45, 2, 12)); emit(5, inner(2000, 50)); emit(5, perm(2000, 50)); emit(5, rnd(2000, 50)); emit(5, rare(2000, 50, 48))
emit(5, two(2000, 50, 500, 600, 2, 5)); emit(5, zipf(2000, 50, 2)); emit(5, blocks(2000, 50)); emit(5, two(2000, 50, 200, 30, 3, 20)); emit(5, rare(2000, 50, 25))
assert pos == 50
