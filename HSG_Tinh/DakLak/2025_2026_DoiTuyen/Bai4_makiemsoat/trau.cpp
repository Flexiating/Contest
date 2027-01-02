// Trâu: đếm số lần xuất hiện của mọi đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    map<vector<int>, pair<int, int>> dem;    // đoạn -> (số lần, vị trí kết thúc muộn nhất)

    for (int i = 0; i < n; i++) {
        vector<int> doan;

        for (int j = i; j < n; j++) {
            doan.push_back(a[j]);
            auto &x = dem[doan];
            x.first++;
            x.second = max(x.second, j + 1);
        }
    }

    array<int, 3> tot = {0, 0, 0};
    for (auto &[doan, x] : dem) tot = max(tot, {x.first, (int)doan.size(), x.second});

    cout << tot[2] - tot[1] + 1 << ' ' << tot[2] << endl;

    return 0;
}
