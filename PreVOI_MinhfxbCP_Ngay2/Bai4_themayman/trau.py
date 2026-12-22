"""Lời giải trâu độc lập: nhân thật các số (số nguyên lớn) rồi kiểm tra căn bậc K nguyên."""
import sys
def ok(x, K):
    if x == 1: return True
    lo, hi = 1, 1 << (x.bit_length() // K + 1)
    while lo < hi:
        m = (lo + hi) // 2
        if m ** K >= x: hi = m
        else: lo = m + 1
    return lo ** K == x
d = list(map(int, sys.stdin.read().split())); n, K = d[:2]; a = d[2:]; r = 0
for i in range(n):
    x = 1
    for j in range(i, n):
        x *= a[j]; r += (x == 1) or (K <= x.bit_length() and ok(x, K))
print(r)
