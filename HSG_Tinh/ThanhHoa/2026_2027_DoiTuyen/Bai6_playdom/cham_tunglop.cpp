// Chậm: quy hoạch động theo từng số đoạn, mỗi lớp O(N log N), tổng O(N D log N)

#include <bits/stdc++.h>
using namespace std;

int n, D, T;
vector<int> nhoNhat, them;

void dung(int v, int l, int r, const vector<int> &f) {
    them[v] = 0;

    if (l == r) {
        nhoNhat[v] = f[l - 1];
        return;
    }

    int m = (l + r) / 2;
    dung(2 * v, l, m, f);
    dung(2 * v + 1, m + 1, r, f);
    nhoNhat[v] = min(nhoNhat[2 * v], nhoNhat[2 * v + 1]);
}

void congDau(int v, int l, int r, int den) {
    if (r <= den) {
        nhoNhat[v]++;
        them[v]++;
        return;
    }

    int m = (l + r) / 2;
    congDau(2 * v, l, m, den);
    if (den > m) congDau(2 * v + 1, m + 1, r, den);
    nhoNhat[v] = min(nhoNhat[2 * v], nhoNhat[2 * v + 1]) + them[v];
}

int hoiDau(int v, int l, int r, int den) {
    if (r <= den) return nhoNhat[v];

    int m = (l + r) / 2;
    int x = hoiDau(2 * v, l, m, den);
    if (den > m) x = min(x, hoiDau(2 * v + 1, m + 1, r, den));
    return x + them[v];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> D >> T;

    vector<int> p(n + 1, 0);
    vector<pair<int, long long>> st;

    for (int i = 1; i <= n; i++) {
        int t;
        cin >> t;

        if (t <= T) {
            long long tam = (long long)i + T - t;
            while (!st.empty() && st.back().second <= tam) st.pop_back();
            st.push_back({i, tam});
        }

        while (!st.empty() && st.back().second < i) st.pop_back();
        if (!st.empty()) p[i] = st.back().first;
    }

    nhoNhat.resize(4 * n + 4);
    them.resize(4 * n + 4);

    vector<int> f(n + 1, 1e9);
    f[0] = 0;

    for (int lop = 0; lop <= D; lop++) {
        vector<int> g(n + 1, 1e9);
        dung(1, 1, n, f);

        for (int r = 1; r <= n; r++) {
            if (p[r] > 0) congDau(1, 1, n, p[r]);
            g[r] = min<int>(1e9, hoiDau(1, 1, n, r));
        }

        f = g;
    }

    cout << f[n] << endl;

    return 0;
}
