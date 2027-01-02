// Sai: quên điều kiện hai đoạn liền nhau phải khác dấu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, l, r;
    string s;
    cin >> n >> l >> r >> s;

    vector<int> f(n + 1, 1e9), p(n + 1);
    unordered_map<int, deque<int>> h;
    f[0] = 0;
    for (int i = 1; i <= n; i++) {
        p[i] = p[i - 1] ^ 1 << (s[i - 1] - 'a');
        if (i >= l && f[i - l] < 1e9) {
            auto &q = h[p[i - l]];
            while (!q.empty() && f[q.back()] >= f[i - l]) q.pop_back();
            q.push_back(i - l);
        }
        for (int d = 0; d < 27; d++) {
            auto it = h.find(p[i] ^ (d < 26 ? 1 << d : 0));
            if (it == h.end()) continue;
            auto &q = it->second;
            while (!q.empty() && q.front() < i - r) q.pop_front();
            if (!q.empty()) f[i] = min(f[i], f[q.front()] + 1);
        }
    }

    cout << (f[n] >= 1e9 ? -1 : f[n]) << '\n';
    return 0;
}
