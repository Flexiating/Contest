"""SHOESORT - trau BFS tren moi hoan vi (N <= 4): so lan doi cho ke nhau it nhat."""
import sys
from collections import deque

def main():
    d = sys.stdin.read().split()
    n = int(d[0]); a = tuple(int(x) for x in d[1:1 + 2 * n])
    def good(s):
        return all(s[2 * i] < 0 and s[2 * i + 1] == -s[2 * i] for i in range(n))
    dist = {a: 0}; q = deque([a])
    while q:
        s = q.popleft()
        if good(s):
            print(dist[s]); return
        for i in range(2 * n - 1):
            t = list(s); t[i], t[i + 1] = t[i + 1], t[i]; t = tuple(t)
            if t not in dist:
                dist[t] = dist[s] + 1; q.append(t)

main()
