// Shipper - đếm số lần xuất hiện, O(N log N)
//
// Đếm số gói của từng màu, rồi lấy số gói lớn nhất trong các màu có không quá M gói.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    map<int, int> soGoi;

    for (int i = 0; i < n; i++) {
        int mau;
        cin >> mau;
        soGoi[mau]++;
    }

    int dapAn = 0;

    for (auto [mau, dem] : soGoi)
        if (dem <= m) dapAn = max(dapAn, dem);

    cout << dapAn << endl;

    return 0;
}
