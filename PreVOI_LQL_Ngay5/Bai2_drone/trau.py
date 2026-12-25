# Trâu theo đúng định nghĩa: liệt kê mọi chuỗi lệnh, mọi ô bắt đầu, mọi hoán vị (gộp theo số lượng còn lại).
import sys
from functools import lru_cache
def main():
    d = sys.stdin.read().split(); n, m = int(d[0]), int(d[1]); g = d[2:2 + n]
    ok = lambda r, c: 0 <= r < n and 0 <= c < m and g[r][c] == '0'
    @lru_cache(None)
    def safe(r, c, u, dn, l, rt):   # mọi thứ tự của phần lệnh còn lại đều đi được từ (r, c)
        if not ok(r, c): return False
        return (not u or safe(r - 1, c, u - 1, dn, l, rt)) and (not dn or safe(r + 1, c, u, dn - 1, l, rt)) \
           and (not l or safe(r, c - 1, u, dn, l - 1, rt)) and (not rt or safe(r, c + 1, u, dn, l, rt - 1))
    @lru_cache(None)
    def good(k): return any(safe(r, c, *k) for r in range(n) for c in range(m))
    # Thêm dần từng lệnh: chuỗi không an toàn thì thêm lệnh vẫn không an toàn.
    cur = {(0, 0, 0, 0): 1} if good((0, 0, 0, 0)) else {}
    ans = 0
    while cur:
        nx = {}
        for k, cnt in cur.items():
            for i in range(4):
                q = k[:i] + (k[i] + 1,) + k[i + 1:]
                if good(q): nx[q] = nx.get(q, 0) + cnt
        ans += sum(nx.values()); cur = nx
    print(ans % 998244353)
sys.setrecursionlimit(10**6); main()
