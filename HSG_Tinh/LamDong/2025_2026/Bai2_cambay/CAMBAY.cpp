// Cạm bẫy - đánh dấu hàng và cột, O(NM)
//
// Tìm giá trị lớn nhất và nhỏ nhất của ma trận, đánh dấu các hàng và các cột có chứa chúng. Số ô an toàn là
// (số hàng không bị đánh dấu) * (số cột không bị đánh dấu).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> a(n, vector<int>(m));
    int lonNhat = INT_MIN;
    int nhoNhat = INT_MAX;

    for (auto &hang : a) {
        for (int &x : hang) {
            cin >> x;
            lonNhat = max(lonNhat, x);
            nhoNhat = min(nhoNhat, x);
        }
    }

    vector<bool> hangBay(n, false);
    vector<bool> cotBay(m, false);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (a[i][j] == lonNhat || a[i][j] == nhoNhat) {
                hangBay[i] = true;
                cotBay[j] = true;
            }
        }
    }

    long long soHang = count(hangBay.begin(), hangBay.end(), false);
    long long soCot = count(cotBay.begin(), cotBay.end(), false);

    cout << soHang * soCot << endl;

    return 0;
}
