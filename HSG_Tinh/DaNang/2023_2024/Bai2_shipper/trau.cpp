// Lời giải trâu: với mỗi gói, đếm lại số gói cùng màu, O(N^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> mau(n);
    for (int &x : mau) cin >> x;

    int dapAn = 0;

    for (int i = 0; i < n; i++) {
        int dem = 0;

        for (int j = 0; j < n; j++) dem += mau[j] == mau[i];

        if (dem <= m) dapAn = max(dapAn, dem);
    }

    cout << dapAn << endl;

    return 0;
}
