// Nới dãy - tham lam từ phải sang trái và gộp trạng thái, O(n * sqrt(max a))
//
// Với một đoạn, xét từ phải sang trái. Số b đứng trước một số có giá trị nhỏ nhất sau khi tách là v thì phải tách b thành
// c = ceil(b / v) phần, tốn c - 1 thao tác, và phần nhỏ nhất nên lớn nhất có thể, tức là floor(b / c).
//
// Gọi S(l, v) là số đầu phải r mà khi xử lí đoạn [l, r], phần nhỏ nhất của số ở vị trí l là v. Với mỗi l, giá trị v chỉ có thể là
// floor(a_l / c), nên có O(sqrt(a_l)) giá trị khác nhau. Mỗi thao tác ở vị trí l được tính trong mọi đoạn có đầu trái từ 1 tới l,
// nên đóng góp của nó được nhân với l.

#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
const int GIA_TRI_LON_NHAT = 100000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    vector<int> soDoan(GIA_TRI_LON_NHAT + 1, 0);

    while (t--) {
        int n;
        cin >> n;

        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        vector<pair<int, int>> trangThai;   // (phần nhỏ nhất, số đầu phải)
        long long ketQua = 0;

        for (int l = n; l >= 1; l--) {
            vector<int> giaTri;
            long long soThaoTac = 0;

            auto ghi = [&](int v, int so) {
                if (soDoan[v] == 0) giaTri.push_back(v);
                soDoan[v] += so;
            };

            for (auto [v, so] : trangThai) {
                int c = (a[l] + v - 1) / v;
                soThaoTac += 1LL * (c - 1) * so;
                ghi(a[l] / c, so);
            }
            ghi(a[l], 1);   // đoạn chỉ gồm vị trí l

            ketQua = (ketQua + soThaoTac % MOD * l) % MOD;

            trangThai.clear();
            for (int v : giaTri) {
                trangThai.push_back({v, soDoan[v]});
                soDoan[v] = 0;
            }
        }

        cout << ketQua << '\n';
    }

    return 0;
}
