"""MAP - trau vet can (bang nho): voi moi kich thuoc h x w, giao hai tap hinh chu nhat con."""
import sys
d = sys.stdin.read().split(); p = 1
for _ in range(int(d[0])):
    m, n = int(d[p]), int(d[p + 1]); a = d[p + 2:p + 2 + m]; b = d[p + 2 + m:p + 2 + 2 * m]; p += 2 + 2 * m
    best = 0
    for h in range(1, m + 1):
        for w in range(1, n + 1):
            f = lambda g: {tuple(r[j:j + w] for r in g[i:i + h]) for i in range(m - h + 1) for j in range(n - w + 1)}
            if h * w > best and f(a) & f(b): best = h * w
    print(best)
