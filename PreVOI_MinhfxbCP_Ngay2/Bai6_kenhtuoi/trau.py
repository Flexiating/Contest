"""Lời giải trâu độc lập: quy hoạch động trên MỌI độ cao nguyên, không đổi biến, không dùng nhận xét nào."""
import sys
d = list(map(int, sys.stdin.read().split())); n = d[0]
p = [0, 0]; dd = [0, 0]; a = [0, d[1]]; w = [0, d[2]]
for i in range(n - 1):
    q, x, y, z = d[3 + 4 * i:7 + 4 * i]; p.append(q); dd.append(x); a.append(y); w.append(z)
M = sum(dd) + 1; lo, hi = min(a[1:]) - M, max(a[1:]) + M; INF = float('inf')
f = [[w[v] * abs(h - a[v]) for h in range(lo, hi + 1)] if v else [] for v in range(n + 1)]
for v in range(n, 1, -1):
    pre = []; m = INF
    for x in f[v]: m = min(m, x); pre.append(m)
    for i in range(len(pre)): f[p[v]][i] += pre[i - dd[v]] if i >= dd[v] else INF
print(min(f[1]))
