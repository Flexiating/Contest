"""Lời giải trâu độc lập: thử từng thời điểm bắt đầu nguyên t, loang trên các cạnh hoạt động suốt [t, t+K]."""
import sys
d = list(map(int, sys.stdin.read().split())); n, K = d[:2]
E = [d[2 + 4 * i:6 + 4 * i] for i in range(n - 1)]; S = set()
for t in range(0, max([e[3] for e in E], default=0) + 1):
    g = [[] for _ in range(n + 1)]
    for u, v, l, r in E:
        if l <= t and t + K <= r: g[u].append(v); g[v].append(u)
    for s in range(1, n + 1):
        seen = {s}; st = [s]
        while st:
            for y in g[st.pop()]:
                if y not in seen: seen.add(y); st.append(y)
        S |= {(s, y) for y in seen if y > s}
print(len(S))
