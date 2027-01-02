// Lời giải trâu: thử mọi cách chọn vệ sĩ.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int, 3>> veSi(m);
    for (auto &[s, t, c] : veSi) cin >> s >> t >> c;

    sort(veSi.begin(), veSi.end());
    long long dapAn = 1e18;

    // Khi đã canh được tới giờ toi, xét tiếp từ vệ sĩ thứ i.
    function<void(int, int, long long)> thu = [&](int i, int toi, long long tien) {
        if (toi == n) dapAn = min(dapAn, tien);
        if (i == m) return;

        thu(i + 1, toi, tien);

        if (veSi[i][0] <= toi) thu(i + 1, max(toi, veSi[i][1]), tien + veSi[i][2]);
    };

    thu(0, 0, 0);
    cout << dapAn << endl;

    return 0;
}
