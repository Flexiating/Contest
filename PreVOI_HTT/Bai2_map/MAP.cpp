// MAP - So khop ban do. Moi testcase O((M + N) * M * N).
// Voi chieu cao h, goi w(h) la chieu rong lon nhat co hinh chu nhat chung h x w. w(h) khong tang theo h,
// nen dung hai con tro: h tang, w giam, tong cong M + N lan kiem tra. Moi lan kiem tra: tinh ma bam
// (mod 2^61 - 1) cua moi hinh h x w trong A, dua vao bang bam, roi tra moi hinh h x w cua B.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
const ull MD = (1ULL << 61) - 1;
static inline ull mul(ull a, ull b) { __uint128_t t = (__uint128_t)a * b; ull r = (ull)(t & MD) + (ull)(t >> 61); return r >= MD ? r - MD : r; }
static inline ull add(ull a, ull b) { ull r = a + b; return r >= MD ? r - MD : r; }
static inline ull sub(ull a, ull b) { return a >= b ? a - b : a + MD - b; }
int M, N;
ull P, Q, pp[105], qq[105];
struct Grid {
    char s[105][105];
    ull col[105][105];        // col[i][j]: ma bam cot j, i ky tu dau
    void init() { for (int j = 0; j < N; j++) { col[0][j] = 0; for (int i = 0; i < M; i++) col[i + 1][j] = add(mul(col[i][j], P), s[i][j]); } }
    // goi f(ma bam) cho moi hinh h x w
    template <class F> bool each(int h, int w, F f) {
        for (int i = 0; i + h <= M; i++) {
            ull pre[105]; pre[0] = 0;
            for (int j = 0; j < N; j++) pre[j + 1] = add(mul(pre[j], Q), sub(col[i + h][j], mul(col[i][j], pp[h])));
            for (int j = 0; j + w <= N; j++) if (f(sub(pre[j + w], mul(pre[j], qq[w])))) return true;
        }
        return false;
    }
} A, B;
const int SZ = 1 << 15;
ull key[SZ]; int stampv[SZ], now = 0;
bool common(int h, int w) {
    now++;
    A.each(h, w, [&](ull x) { int p = (x * 0x9E3779B97F4A7C15ULL) >> 49; while (stampv[p] == now && key[p] != x) p = (p + 1) & (SZ - 1); stampv[p] = now; key[p] = x; return false; });
    return B.each(h, w, [&](ull x) { int p = (x * 0x9E3779B97F4A7C15ULL) >> 49; while (stampv[p] == now) { if (key[p] == x) return true; p = (p + 1) & (SZ - 1); } return false; });
}
int main() {
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    P = rng() % (MD - 1000) + 500; Q = rng() % (MD - 1000) + 500;
    pp[0] = qq[0] = 1; for (int i = 1; i < 105; i++) { pp[i] = mul(pp[i - 1], P); qq[i] = mul(qq[i - 1], Q); }
    int T; if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        scanf("%d %d", &M, &N);
        for (int i = 0; i < M; i++) scanf("%104s", A.s[i]);
        for (int i = 0; i < M; i++) scanf("%104s", B.s[i]);
        A.init(); B.init();
        int best = 0, w = N;
        for (int h = 1; h <= M && w; h++) {
            while (w && !common(h, w)) w--;
            best = max(best, h * w);
        }
        printf("%d\n", best);
    }
}
