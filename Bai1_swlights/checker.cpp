// SWLIGHTS - checker: checker <input> <output thi sinh> <dap an>. Thoat 0 neu dung, 1 neu sai (ly do ra stderr).
// YES/NO phai trung dap an; voi YES, day thao tac phai hop le va cho dung trang thai cuoi.
// Trang thai cuoi tinh trong O(s + m) bang nhan xet trong SWLIGHTS.cpp; neu day ngan thi mo phong truc tiep de doi chieu.
#include <bits/stdc++.h>
using namespace std;

static void fail(const string &why) { fprintf(stderr, "WA: %s\n", why.c_str()); exit(1); }

struct Tok {
    ifstream f;
    explicit Tok(const char *p) : f(p) { if (!f) { fprintf(stderr, "cannot open %s\n", p); exit(2); } }
    bool next(string &s) { return bool(f >> s); }
};
static long long num(Tok &t, long long lo, long long hi, const char *what) {
    string s;
    if (!t.next(s)) fail(string("thieu ") + what);
    if (s.empty() || s.size() > 18) fail(string("so khong hop le: ") + what);
    size_t i = s[0] == '-' ? 1 : 0;
    if (i == s.size()) fail(string("so khong hop le: ") + what);
    for (size_t j = i; j < s.size(); j++) if (!isdigit((unsigned char)s[j])) fail(string("so khong hop le: ") + what);
    long long v = stoll(s);
    if (v < lo || v > hi) fail(string("ngoai khoang: ") + what);
    return v;
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: checker in out ans\n"); return 2; }
    Tok in(argv[1]), out(argv[2]), ans(argv[3]);
    long long T = num(in, 1, 50000, "t"), total = 0;
    for (long long tc = 0; tc < T; tc++) {
        int n = num(in, 1, 100000, "n"), m = num(in, 0, 200000, "m");
        vector<int> a(m), b(m), c(m);
        for (int i = 0; i < m; i++) { a[i] = num(in, 1, n, "a"); b[i] = num(in, 1, n, "b"); c[i] = num(in, 0, 1, "c"); }
        vector<int> d(n + 1);
        for (int i = 1; i <= n; i++) d[i] = num(in, 0, 1, "d");

        string ja, pa;
        if (!ans.next(ja)) { fprintf(stderr, "dap an thieu\n"); return 2; }
        if (!out.next(pa)) fail("thieu YES/NO o bo " + to_string(tc + 1));
        if (pa != "YES" && pa != "NO") fail("can YES hoac NO o bo " + to_string(tc + 1));
        if (ja != pa) fail("YES/NO sai o bo " + to_string(tc + 1));
        if (ja == "YES") { long long s = num(ans, 0, 1000000, "s dap an"); for (long long i = 0; i < 2 * s; i++) num(ans, 0, 100000, "dap an"); }
        if (pa == "NO") continue;

        long long s = num(out, 0, 1000000, "s");
        total += s;
        if (total > 1000000) fail("tong so thao tac vuot 10^6");
        vector<int> st(n + 1, 0), lastOn(n + 1, -1), lastOff(n + 1, -1);
        vector<pair<int, int>> ops(s);
        for (long long i = 0; i < s; i++) {
            int v = num(out, 1, n, "v"), x = num(out, 0, 1, "x");
            ops[i] = {v, x};
            if (st[v] != x) { st[v] = x; (x ? lastOn : lastOff)[v] = (int)i; }
        }
        for (int i = 1; i <= n; i++) if (st[i] != d[i]) fail("den toa nha " + to_string(i) + " sai o bo " + to_string(tc + 1));
        vector<int> fin(m);
        for (int i = 0; i < m; i++) {
            int x = a[i], y = b[i];
            if (st[x] == st[y]) fin[i] = st[x];
            else { int u = st[x] ? x : y, z = st[x] ? y : x; fin[i] = lastOn[u] < lastOff[z] ? 1 : 0; }
            if (fin[i] != c[i]) fail("den hanh lang " + to_string(i + 1) + " sai o bo " + to_string(tc + 1));
        }
        // Doi chieu voi mo phong truc tiep khi nho.
        if ((long long)s * (m + 1) <= 20000000) {
            vector<vector<int>> inc(n + 1);
            for (int i = 0; i < m; i++) { inc[a[i]].push_back(i); inc[b[i]].push_back(i); }
            vector<int> bs(n + 1, 0), cs(m, 0);
            for (auto [v, x] : ops) {
                bs[v] = x;
                for (int e : inc[v]) if (bs[a[e]] == bs[b[e]]) cs[e] = bs[a[e]];
            }
            for (int i = 0; i < m; i++) if (cs[i] != fin[i]) { fprintf(stderr, "checker tu mau thuan o hanh lang %d\n", i + 1); return 3; }
        }
    }
    string extra;
    if (out.next(extra)) fail("thua du lieu o cuoi");
    return 0;
}
