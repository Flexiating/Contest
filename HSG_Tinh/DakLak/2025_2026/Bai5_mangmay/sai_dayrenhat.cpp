// Sai: lấy C - 1 dây rẻ nhất, không xét xem dây có nằm trên chu trình hay không.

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

    goc.resize(n + 1);
    iota(goc.begin(), goc.end(), 0);
    vector<int> chiPhi(m);
    int C = n;

    for (int &c : chiPhi) {
        int u, v;
        cin >> u >> v >> c;
        int x = timGoc(u), y = timGoc(v);
        if (x != y) goc[x] = y, C--;
    }

    sort(chiPhi.begin(), chiPhi.end());
    cout << accumulate(chiPhi.begin(), chiPhi.begin() + C - 1, 0LL) << endl;

    return 0;
}
