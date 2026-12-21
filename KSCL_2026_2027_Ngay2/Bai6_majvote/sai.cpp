// MAJVOTE - loi giai SAI de kiem tra test (tham so mode): 1 = dao luat hoa (nhom khong thich duoc giu),
// 2 = to hop bang giai thua va nghich dao Fermat (sai khi MOD <= N).
// Goc: MAJVOTE - Da so phieu.
// Sau diem j, moi ban con lai co cung j y kien dau: thuat toan di xuong cay tien to (trie) cua cac xau trong S.
// Tai nut v, nhanh 1 (thich) thang neu so ban cua S trong nhanh 1 >= so ban trong nhanh 0, nguoc lai nhanh 0 thang.
// G_v(t) = so cach chon phan S nam ngoai cay con v sao cho moi lan re tu goc toi v deu dung huong,
// biet |S giao cay con v| = t. Goc: G = 1. Xuong con u (anh em w, kich thuoc |w|):
//   G_u(t) = sum_a C(|w|, a) * G_v(t + a), voi a <= t neu u la nhanh 1, a < t neu u la nhanh 0.
// Tong chi phi = tong |u| * |w| tren cac nut re nhanh = O(N^2).
// La gom g ban co cung xau: dap an moi ban = sum_{c=1..g} C(g-1, c-1) * G_la(c).
// MOD co the nho hon N nen to hop tinh bang tam giac Pascal (khong dung nghich dao giai thua).
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

int N, M; ull MOD; int MODE;
vector<ull> fct, ifct;
static ull pw(ull b, ull e) { ull r = 1 % MOD; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
vector<string> s;
vector<int> ord, lcp;
vector<unsigned> pas;            // tam giac Pascal: C(n, k) o vi tri n*(n+1)/2 + k
vector<ull> ans;
static inline ull C(int n, int k) { if (MODE == 2) return fct[n] * ifct[k] % MOD * ifct[n - k] % MOD; return pas[(size_t)n * (n + 1) / 2 + k]; }

// Doan [lo, hi) trong thu tu da sap xep, tat ca chung tien to do dai d; G[t] voi t = 0..hi-lo.
void solve(int lo, int hi, int d, vector<ull> G) {
    int sz = hi - lo;
    int D = M;
    for (int i = lo; i + 1 < hi; i++) D = min(D, lcp[i]);
    if (D >= M) {                                   // la: cac ban co cung xau
        ull r = 0;
        for (int c = 1; c <= sz; c++) r = (r + C(sz - 1, c - 1) * G[c]) % MOD;
        for (int i = lo; i < hi; i++) ans[ord[i]] = r;
        return;
    }
    int mid = lo;                                    // nhom bit 0 dung truoc nhom bit 1
    while (s[ord[mid]][D] == '0') mid++;
    int z = mid - lo, o = hi - mid;
    vector<ull> G0(z + 1, 0), G1(o + 1, 0);
    for (int t = 1; t <= z; t++) {                   // nhanh 0 thang: so ban nhanh 1 la a < t
        ull acc = 0;
        for (int a = 0; a <= o && (MODE == 1 ? a <= t : a < t); a++) acc = (acc + C(o, a) * G[t + a]) % MOD;
        G0[t] = acc;
    }
    for (int t = 1; t <= o; t++) {                   // nhanh 1 thang: so ban nhanh 0 la a <= t
        ull acc = 0;
        for (int a = 0; a <= z && (MODE == 1 ? a < t : a <= t); a++) acc = (acc + C(z, a) * G[t + a]) % MOD;
        G1[t] = acc;
    }
    G.clear(); G.shrink_to_fit();
    if (z <= o) { solve(lo, mid, D + 1, std::move(G0)); solve(mid, hi, D + 1, std::move(G1)); }
    else { solve(mid, hi, D + 1, std::move(G1)); solve(lo, mid, D + 1, std::move(G0)); }
}

int main(int argc, char **argv) {
    MODE = atoi(argv[1]);
    if (scanf("%d %d %llu", &N, &M, &MOD) != 3) return 0;
    s.resize(N);
    static char buf[1105];
    for (int i = 0; i < N; i++) { scanf("%1100s", buf); s[i] = buf; }
    ord.resize(N); iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [](int a, int b) { return s[a] < s[b]; });
    lcp.assign(N, 0);
    for (int i = 0; i + 1 < N; i++) { int k = 0; const string &a = s[ord[i]], &b = s[ord[i + 1]]; while (k < M && a[k] == b[k]) k++; lcp[i] = k; }
    pas.assign((size_t)(N + 1) * (N + 2) / 2, 0);
    for (int n = 0; n <= N; n++) {
        size_t b = (size_t)n * (n + 1) / 2, pb = (size_t)(n - 1) * n / 2;
        pas[b] = 1 % MOD; pas[b + n] = 1 % MOD;
        for (int k = 1; k < n; k++) pas[b + k] = (pas[pb + k - 1] + pas[pb + k]) % MOD;
    }
    fct.assign(N + 1, 1 % MOD); ifct.assign(N + 1, 1 % MOD);
    for (int i = 1; i <= N; i++) fct[i] = fct[i - 1] * i % MOD;
    for (int i = 0; i <= N; i++) ifct[i] = pw(fct[i], MOD - 2);
    ans.assign(N, 0);
    solve(0, N, 0, vector<ull>(N + 1, 1 % MOD));
    string out;
    for (int i = 0; i < N; i++) { if (i) out += ' '; out += to_string(ans[i]); }
    puts(out.c_str());
}
