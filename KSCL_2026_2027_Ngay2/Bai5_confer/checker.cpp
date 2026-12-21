// CONFER - checker: checker <input> <output thi sinh> <dap an>. Thoat 0 neu dung, 1 neu sai.
// Moi bo: dung n/2 chi so khac nhau trong [1, n]; tap tuong thich lon nhat cua cac su kien duoc chon = m/2.
// Tap tuong thich lon nhat tinh bang tham lam theo dau mut phai. Neu dat BRUTE=1 va n <= 20 thi tinh them
// bang vet can de doi chieu.
#include <bits/stdc++.h>
using namespace std;
static void fail(const string &w) { fprintf(stderr, "WA: %s\n", w.c_str()); exit(1); }
struct Tok { ifstream f; explicit Tok(const char *p) : f(p) { if (!f) { fprintf(stderr, "cannot open %s\n", p); exit(2); } } bool next(string &s) { return bool(f >> s); } };
static long long num(Tok &t, long long lo, long long hi, const char *w) {
    string s; if (!t.next(s)) fail(string("thieu ") + w);
    if (s.empty() || s.size() > 18) fail(string("so khong hop le: ") + w);
    for (size_t j = (s[0] == '-'); j < s.size(); j++) if (!isdigit((unsigned char)s[j])) fail(string("so khong hop le: ") + w);
    if (s == "-") fail("so khong hop le");
    long long v = stoll(s); if (v < lo || v > hi) fail(string("ngoai khoang: ") + w); return v;
}
static int mis(const vector<pair<long long, long long>> &v) {
    vector<pair<long long, long long>> s(v);
    sort(s.begin(), s.end(), [](auto &a, auto &b) { return a.second < b.second; });
    long long last = LLONG_MIN; int c = 0;
    for (auto &p : s) if (p.first > last) { last = p.second; c++; }
    return c;
}
static int misBrute(const vector<pair<long long, long long>> &v) {
    int n = v.size(), best = 0;
    for (int S = 0; S < (1 << n); S++) {
        int c = __builtin_popcount(S); if (c <= best) continue;
        bool ok = true;
        for (int i = 0; i < n && ok; i++) if (S >> i & 1) for (int j = i + 1; j < n && ok; j++) if (S >> j & 1)
            if (!(v[i].second < v[j].first || v[j].second < v[i].first)) ok = false;
        if (ok) best = c;
    }
    return best;
}
int main(int argc, char **argv) {
    if (argc < 4) return 2;
    Tok in(argv[1]), out(argv[2]);
    bool brute = getenv("BRUTE") != nullptr;
    int T = num(in, 1, 50000, "t");
    for (int tc = 1; tc <= T; tc++) {
        int n = num(in, 2, 100000, "n");
        vector<pair<long long, long long>> v(n);
        for (auto &p : v) { p.first = num(in, 1, 1000000000, "l"); p.second = num(in, p.first + 1, 1000000000, "r"); }
        int m = mis(v);
        if (brute && n <= 20 && misBrute(v) != m) { fprintf(stderr, "checker tu mau thuan\n"); return 3; }
        vector<char> seen(n, 0); vector<pair<long long, long long>> ch;
        for (int k = 0; k < n / 2; k++) {
            int x = num(out, 1, n, "chi so");
            if (seen[x - 1]) fail("chi so lap lai o bo " + to_string(tc));
            seen[x - 1] = 1; ch.push_back(v[x - 1]);
        }
        int got = mis(ch);
        if (brute && (int)ch.size() <= 20 && misBrute(ch) != got) { fprintf(stderr, "checker tu mau thuan\n"); return 3; }
        if (got != m / 2) fail("bo " + to_string(tc) + ": tap tuong thich lon nhat la " + to_string(got) + ", can " + to_string(m / 2));
    }
    string extra; if (out.next(extra)) fail("thua du lieu o cuoi");
    return 0;
}
