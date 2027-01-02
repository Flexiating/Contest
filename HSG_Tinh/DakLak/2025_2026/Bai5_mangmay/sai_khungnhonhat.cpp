// Sai: giữ lại rừng khung nhỏ nhất, nên các dây thừa lại là các dây đắt.

#include <bits/stdc++.h>
using namespace std;

vector<int> goc;

int timGoc(int x) {
    while (goc[x] != x) x = goc[x] = goc[goc[x]];
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int, 3>> day(m);
    for (auto &[c, u, v] : day) cin >> u >> v >> c;
    sort(day.begin(), day.end());

    goc.resize(n + 1);
    iota(goc.begin(), goc.end(), 0);

    int C = n;
    vector<int> thua;

    for (auto [c, u, v] : day) {
        int x = timGoc(u), y = timGoc(v);
        if (x == y) thua.push_back(c);
        else goc[x] = y, C--;
    }

    cout << accumulate(thua.begin(), thua.begin() + C - 1, 0LL) << endl;

    return 0;
}
