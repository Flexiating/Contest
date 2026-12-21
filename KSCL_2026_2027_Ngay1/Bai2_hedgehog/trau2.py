"""HEDGEHOG - vet can moi tap con (N <= 16): tap con hop le neu sap theo (x, y) thi y khong giam."""
import sys

def main():
    data = sys.stdin.read().split()
    n = int(data[0])
    pts = sorted((int(data[1 + 3 * i]), int(data[2 + 3 * i]), int(data[3 + 3 * i])) for i in range(n))
    best = (0, 0)
    for mask in range(1, 1 << n):
        chosen = [pts[i] for i in range(n) if mask >> i & 1]
        if all(chosen[i][1] <= chosen[i + 1][1] for i in range(len(chosen) - 1)):
            diff = abs(sum(1 if c[2] == 1 else -1 for c in chosen))
            cand = (len(chosen), -diff)
            if cand > best: best = cand
    print(best[0], -best[1])

main()
