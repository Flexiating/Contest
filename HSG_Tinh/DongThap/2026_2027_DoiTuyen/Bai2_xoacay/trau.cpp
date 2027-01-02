// Xoá cây hai màu - lời giải trâu: BFS trên mọi trạng thái (mỗi đỉnh: trắng, đen, đã xoá).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;
    vector<vector<int>> ke(n);
    for (int i = 1, a, b; i < n; i++) cin >> a >> b, ke[a - 1].push_back(b - 1), ke[b - 1].push_back(a - 1);
    if (n > 12) for (;;) ;

    map<string, int> d;
    queue<string> q;
    d[s] = 0, q.push(s);

    while (!q.empty()) {
        string t = q.front();
        q.pop();
        int k = d[t];
        if (t == string(n, '.')) { cout << k << '\n'; return 0; }

        auto them = [&](const string &x) { if (!d.count(x)) d[x] = k + 1, q.push(x); };

        for (int u = 0; u < n; u++) if (t[u] != '.') {
            string x = t;
            x[u] ^= 1;
            them(x);

            x = t;
            vector<int> st = {u};
            char c = t[u];
            x[u] = '.';
            while (!st.empty()) { int a = st.back(); st.pop_back(); for (int b : ke[a]) if (x[b] == c) x[b] = '.', st.push_back(b); }
            them(x);
        }
    }
}
