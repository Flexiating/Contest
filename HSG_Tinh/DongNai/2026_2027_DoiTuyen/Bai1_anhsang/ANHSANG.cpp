// Lễ hội ánh sáng - O(N^2 log N)
//
// Nếu chọn tâm đối xứng O thì điểm nào chưa có điểm đối xứng qua O phải thêm
// một điểm. Vậy cần tâm O giữ được nhiều điểm nhất.
//
// Điểm p và điểm q đối xứng qua O khi p + q = 2 * O. Với mỗi cặp p, q (kể cả
// p = q), ghi lại tổng p + q; cặp khác nhau giữ được 2 điểm, p = q giữ 1 điểm.
// Sắp xếp các tổng rồi tìm tổng có số điểm giữ được lớn nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> diem(n);
    for (auto &[x, y] : diem) cin >> x >> y;

    vector<tuple<int, int, int>> tong;   // (tổng x, tổng y, số điểm giữ được)
    tong.reserve(n * (n + 1) / 2);

    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            int x = diem[i].first + diem[j].first;
            int y = diem[i].second + diem[j].second;

            tong.push_back({x, y, i == j ? 1 : 2});
        }
    }

    sort(tong.begin(), tong.end());

    int giuNhieuNhat = 0, dangGiu = 0;
    pair<int, int> truoc = {INT_MIN, INT_MIN};

    for (auto [x, y, so] : tong) {
        if (make_pair(x, y) != truoc) {
            dangGiu = 0;
            truoc = {x, y};
        }

        dangGiu += so;
        giuNhieuNhat = max(giuNhieuNhat, dangGiu);
    }

    cout << n - giuNhieuNhat << '\n';

    return 0;
}
