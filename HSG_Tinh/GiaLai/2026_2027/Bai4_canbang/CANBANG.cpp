// Khu vực cân bằng - cố định hai hàng rồi dùng tổng tiền tố, O(min(m, n) * m * n * k)
//
// Coi 'A' là 1, 'B' là -1. Xoay bảng để số hàng không lớn hơn số cột, khi đó số hàng không quá căn bậc hai của m * n.
//
// Với mỗi cặp hàng trên, hàng dưới, gọi P_j là tổng của j cột đầu. Với mỗi j cần tìm i nhỏ nhất có |P_j - P_i| <= k. Lưu vị
// trí xuất hiện đầu tiên của từng giá trị P, rồi lấy giá trị nhỏ nhất trong 2k + 1 ô liền nhau.

#include <bits/stdc++.h>
using namespace std;

int giaiMotBo() {
    int m, n, k;
    cin >> m >> n >> k;

    vector<string> bang(m);
    for (string &s : bang) cin >> s;

    if (m > n) {
        vector<string> xoay(n, string(m, ' '));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) xoay[j][i] = bang[i][j];
        }

        swap(bang, xoay);
        swap(m, n);
    }

    const int CHUA_CO = 1000000000;
    const int LECH = m * n + k;

    vector<int> viTriDau(2 * LECH + 1, CHUA_CO);
    vector<int> tongCot(n), p(n + 1);

    int ketQua = 0;

    for (int tren = 0; tren < m; tren++) {
        fill(tongCot.begin(), tongCot.end(), 0);

        for (int duoi = tren; duoi < m; duoi++) {
            int chieuCao = duoi - tren + 1;
            int totNhat = 0;

            p[0] = LECH;
            viTriDau[LECH] = 0;

            for (int j = 1; j <= n; j++) {
                tongCot[j - 1] += bang[duoi][j - 1] == 'A' ? 1 : -1;
                p[j] = p[j - 1] + tongCot[j - 1];

                int &dau = viTriDau[p[j]];
                dau = min(dau, j);

                int i = CHUA_CO;
                for (int v = p[j] - k; v <= p[j] + k; v++) i = min(i, viTriDau[v]);

                totNhat = max(totNhat, j - i);
            }

            ketQua = max(ketQua, totNhat * chieuCao);

            for (int j = 0; j <= n; j++) viTriDau[p[j]] = CHUA_CO;
        }
    }

    return ketQua;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) cout << giaiMotBo() << '\n';

    return 0;
}
