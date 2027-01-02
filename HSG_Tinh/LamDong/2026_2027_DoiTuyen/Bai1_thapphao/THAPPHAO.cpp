// Tháp phao - tổng dồn và bảng thưa, O(n log n + q)
//
// Cho phao đỏ giá trị 1, phao xanh giá trị -1. Trong một tháp hai màu xen kẽ, nên trên mọi đoạn
// kích thước liên tiếp, số phao đỏ và số phao xanh của một tháp lệch nhau nhiều nhất 1. Vậy số
// tháp ít nhất là trị tuyệt đối lớn nhất của tổng một đoạn nằm trong [l, r]; cách xếp tham lam
// đạt được đúng giá trị này.
//
// Với tổng dồn p, giá trị đó bằng max(p) - min(p) trên các vị trí từ l - 1 tới r.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string s;
    cin >> n >> q >> s;

    vector<vector<int>> lon(1, vector<int>(n + 1, 0));

    for (int i = 1; i <= n; i++) lon[0][i] = lon[0][i - 1] + (s[i - 1] == 'R' ? 1 : -1);

    vector<vector<int>> nho = lon;

    for (int k = 1; (1 << k) <= n + 1; k++) {
        lon.push_back(lon[k - 1]);
        nho.push_back(nho[k - 1]);

        for (int i = 0; i + (1 << k) <= n + 1; i++) {
            lon[k][i] = max(lon[k - 1][i], lon[k - 1][i + (1 << (k - 1))]);
            nho[k][i] = min(nho[k - 1][i], nho[k - 1][i + (1 << (k - 1))]);
        }
    }

    while (q--) {
        int l, r;
        cin >> l >> r;
        l--;

        int k = __lg(r - l + 1), dau = r - (1 << k) + 1;
        cout << max(lon[k][l], lon[k][dau]) - min(nho[k][l], nho[k][dau]) << '\n';
    }

    return 0;
}
