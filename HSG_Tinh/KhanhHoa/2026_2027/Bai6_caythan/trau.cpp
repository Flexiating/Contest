// Lời giải trâu: với mỗi câu hỏi, tìm đường đi rồi thử mọi cách chọn màu.

#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<vector<int>> ke;
vector<long long> a, b;
vector<int> duong;

bool tim(int u, int cha, int dich) {
    duong.push_back(u);
    if (u == dich) return true;

    for (int v : ke[u])
        if (v != cha && tim(v, u, dich)) return true;

    duong.pop_back();
    return false;
}

long long thu(size_t i, int lech) {
    if (abs(lech) > 2) return LLONG_MIN / 2;
    if (i == duong.size()) return 0;

    return max(a[duong[i]] + thu(i + 1, lech + 1), b[duong[i]] + thu(i + 1, lech - 1));
}

int main() {
    cin >> n >> q;

    a.resize(n + 1);
    b.resize(n + 1);
    ke.resize(n + 1);

    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    while (q--) {
        int u, v;
        cin >> u >> v;
        duong.clear();
        tim(u, 0, v);
        cout << thu(0, 0) << '\n';
    }

    return 0;
}
