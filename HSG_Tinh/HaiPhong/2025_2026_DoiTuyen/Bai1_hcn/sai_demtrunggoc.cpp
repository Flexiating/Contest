// Sai: đếm các điểm ở góc hai lần.

#include <bits/stdc++.h>
using namespace std;

int demTrong(const map<int, vector<int>> &nhom, int khoa, int l, int r) {
    auto it = nhom.find(khoa);
    if (it == nhom.end()) return 0;

    const vector<int> &v = it->second;

    return upper_bound(v.begin(), v.end(), r) - lower_bound(v.begin(), v.end(), l);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    map<int, vector<int>> theoX, theoY;

    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        theoX[x].push_back(y);
        theoY[y].push_back(x);
    }

    for (auto &[x, ds] : theoX) sort(ds.begin(), ds.end());
    for (auto &[y, ds] : theoY) sort(ds.begin(), ds.end());

    while (q--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        int dem = demTrong(theoX, x1, y1, y2) + demTrong(theoX, x2, y1, y2);
        dem += demTrong(theoY, y1, x1, x2) + demTrong(theoY, y2, x1, x2);

        cout << dem << '\n';
    }

    return 0;
}
