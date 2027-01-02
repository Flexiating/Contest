// Sai: màu có nhiều hơn M gói vẫn nhận, chỉ giao M gói.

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
    for (auto [mau, dem] : soGoi) dapAn = max(dapAn, min(dem, m));

    cout << dapAn << endl;

    return 0;
}
