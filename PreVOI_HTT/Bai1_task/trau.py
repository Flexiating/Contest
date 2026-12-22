"""TASK - trau vet can moi cach chia (n nho): thu moi tap k-1 vi tri cat."""
import sys
from itertools import combinations
d = list(map(int, sys.stdin.read().split())); n, k = d[:2]; a = d[2:2 + n]; b = d[2 + n:2 + 2 * n]
best = None
for c in combinations(range(1, n), k - 1):
    p = (0,) + c + (n,)
    v = sum(max(a[p[i]:p[i + 1]]) + max(b[p[i]:p[i + 1]]) for i in range(k))
    if best is None or v < best: best = v
print(best)
