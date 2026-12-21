"""AMUSEPARK - cach thu hai (n <= 13): dinh ly Stanley, so cach dinh huong khong chu trinh = (-1)^n * P(-1),
P la da thuc to mau. P(k) = sum_j a_j * k(k-1)...(k-j+1), a_j = so cach chia dinh thanh j tap doc lap (khong thu tu).
Dap an = (so cach) * m / 2, tinh bang so nguyen chinh xac roi lay modulo."""
import sys

def main():
    data = sys.stdin.read().split()
    n, m = int(data[0]), int(data[1])
    adj = [0] * n
    for i in range(m):
        a, b = int(data[2 + 2 * i]) - 1, int(data[3 + 2 * i]) - 1
        adj[a] |= 1 << b; adj[b] |= 1 << a
    full = 1 << n
    indep = [False] * full; indep[0] = True
    for T in range(1, full):
        v = (T & -T).bit_length() - 1; R = T & (T - 1)
        indep[T] = indep[R] and not (adj[v] & R)
    # h[S][j]: so cach chia S thanh j tap doc lap; khoi chua dinh thap nhat cua S duoc chon truoc
    h = [None] * full
    h[0] = [1]
    for S in range(1, full):
        low = S & -S; rest = S ^ low
        acc = [0] * (bin(S).count("1") + 1)
        sub = rest
        while True:
            T = sub | low
            if indep[T]:
                prev = h[S ^ T]
                for j, c in enumerate(prev):
                    if c: acc[j + 1] += c
            if sub == 0: break
            sub = (sub - 1) & rest
        h[S] = acc
    P = 0
    for j, a in enumerate(h[full - 1]):
        falling = 1
        for i in range(j): falling *= (-1 - i)
        P += a * falling
    acyclic = (-1) ** n * P
    assert (acyclic * m) % 2 == 0
    print(acyclic * m // 2 % 1000000007)

main()
