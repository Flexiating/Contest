"""Sinh 50 test: python3 gen_tests.py tests. Sau do chay loi giai chinh de co file .out.
Trang web gioi han 4 MB moi file va 64 MB moi bai, nen test n = 3*10^5 dung so nho, test so lon dung n khoang 10^5."""
import random, sys, pathlib
OUT = pathlib.Path(sys.argv[1]); random.seed(2026122503); pos = 0
def emit(sub, cases):
    global pos; pos += 1; sn = sum(len(c[0]) for c in cases); L = [str(len(cases))]
    assert 1 <= len(cases) <= 10**5 and sn <= 3 * 10**5 and (sub != 1 or len(cases) == 5) and (sub != 2 or sn <= 5000)
    for b, d, p, x in cases:
        n = len(b); assert 2 <= n and len(d) == n - 1 and sorted(p) == list(range(1, n + 1)) and len(x) == n and set(x) <= {0, 1}
        assert 1 <= min(b) and max(b) <= 10**15 and 0 <= min(d) and max(d) <= 10**9
        assert sub != 1 or (n <= 8 and max(b) <= 8)
        assert sub != 3 or p == list(range(1, n + 1)); assert sub != 4 or not any(x)
        L += [str(n)] + [" ".join(map(str, v)) for v in (b, d, p, x)]
    s = "\n".join(L) + "\n"; assert len(s) <= 4194304, (pos, len(s))
    q = OUT / f"sub{sub}"; q.mkdir(parents=True, exist_ok=True); (q / f"{pos:02d}.inp").write_text(s)
def perm(n, kind):
    p = list(range(1, n + 1))
    if kind == "id": return p
    if kind == "rev": return p[::-1]
    if kind == "rand": random.shuffle(p); return p
    if kind == "ends": return [p[i // 2] if i % 2 == 0 else p[n - 1 - i // 2] for i in range(n)]   # 1, n, 2, n-1, ...
    if kind == "mid":                           # chia doi: trung diem truoc
        out, q = [], [(1, n)]
        for l, r in q:
            if l <= r: m = (l + r) // 2; out.append(m); q += [(l, m - 1), (m + 1, r)]
        return out
    if kind == "sqrt":                          # moc cach deu truoc, roi quet tung khoang tu phai sang
        k = max(2, int(n ** .5)); a = p[::k]; s = set(a); random.shuffle(a); return a + [v for v in p[::-1] if v not in s]
def bits(n, kind):
    if kind == "0": return [0] * n
    if kind == "1": return [1] * n
    if kind == "alt": return [i % 2 for i in range(n)]
    return [int(random.random() < float(kind)) for _ in range(n)]
def case(n, B, D, pk, xk, shape="walk", zero=0.0):
    d = [0 if random.random() < zero else random.randint(max(0, D // 3), D) for _ in range(n - 1)]
    if shape == "rand": b = [random.randint(1, B) for _ in range(n)]
    elif shape == "high": b = [random.randint(max(1, B - B // 1000), B) for _ in range(n)]
    elif shape == "valley":                     # vai tram co b rat thap keo cac tram o xa xuong
        b = [random.randint(max(1, B // 2), B) for _ in range(n)]
        for _ in range(max(1, min(20, n // 5))): b[random.randrange(n)] = random.randint(1, max(1, B // 50))
    else:                                       # b di dang gan bang d: can tren va can duoi deu co tac dung
        v = random.randint(max(1, B // 4), max(1, 3 * B // 4)); b = [v]
        for t in d: v += random.randint(-int(1.4 * t) - 1, int(1.4 * t) + 1); v = max(1, min(B, v if v > 0 else -v)); b.append(v)
    return b, d, perm(n, pk), bits(n, xk)
R = random.choice
def small(n, sub):                              # du lieu nho nhung du kieu
    B = R([1, 3, 6, 8, 8]) if sub == 1 else R([1, 5, 30, 10**4, 10**15])
    return case(n, B, R([0, 1, 2, 3]) if sub == 1 else R([0, 1, 3, 100, 10**9]), "id" if sub == 3 else R(["rand", "rand", "ends", "mid", "rev"]),
                "0" if sub == 4 else R([".5", ".5", ".3", "alt", "1", "0"]), R(["walk", "rand", "valley"]), R([0, .3]))
def many(total, lo, hi, sub, cap=10**5):
    out = []
    while total >= lo and len(out) < cap: n = min(total, random.randint(lo, hi)); total -= n; out.append(small(n, sub))
    return out

for k in range(10): emit(1, [small(random.randint(2, 8) if k else random.randint(2, 4), 1) if k < 5 else small(8, 1) for _ in range(5)])
emit(2, [([3, 6, 4, 2, 5], [5, 3, 4, 2], [4, 2, 5, 1, 3], [1, 0, 1, 0, 0])])
emit(2, many(5000, 2, 6, 2)); emit(2, [case(5000, 10**15, 10**9, "ends", ".5")]); emit(2, [case(5000, 10**12, 10**9, "rand", ".5")]); emit(2, [case(5000, 10**4, 20, "mid", "alt", "valley")])
emit(2, [case(5000, 10**15, 10**9, "ends", ".5", "high")]); emit(2, many(5000, 50, 400, 2)); emit(2, [case(5000, 10**9, 10**6, "sqrt", ".3")]); emit(2, [case(5000, 5000, 5, "rand", ".5", "rand", .4)]); emit(2, [case(2500, 10**13, 10**9, "rev", ".5"), case(2500, 10**11, 10**9, "rand", "1", "high")])
def big(sub):
    pk = (lambda k: "id") if sub == 3 else (lambda k: k); xk = (lambda k: "0") if sub == 4 else (lambda k: k)
    emit(sub, many(600, 2, 8, sub))
    emit(sub, [case(300000, 99, 3, pk("ends"), xk(".5"))])
    emit(sub, [case(100000, 10**15, 10**9, pk("ends"), xk(".5"))])
    emit(sub, many(140000, 2, 3, sub))
    emit(sub, [case(40000, 10**13, 10**9, pk("rand"), xk(".5"))])
    emit(sub, [case(30000, 10**15, 10**9, pk("rand"), xk(".5"), "high")])
    emit(sub, [case(60000, 10**6, 60, pk("mid"), xk("alt"), "valley")])
    emit(sub, many(40000, 100, 9000, sub))
    emit(sub, [case(60000, 10**9, 10**6, pk("sqrt"), xk(".3"), "valley", .1)])
    emit(sub, [case(40000, 10**14, 10**9, pk("rand"), xk(".6"), "valley")])
big(3); big(4); big(5)
assert pos == 50
