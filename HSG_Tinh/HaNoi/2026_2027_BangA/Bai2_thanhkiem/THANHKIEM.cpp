// Thanh kiếm - O(N log N)
//
// Xét các thanh kiếm theo sức tấn công giảm dần; nếu bằng nhau thì xét
// thanh có phòng thủ lớn hơn trước. Khi đó mọi thanh có thể "đè" thanh
// đang xét đều đã được xét. Thanh đang xét hữu ích khi phòng thủ của nó
// lớn hơn mọi giá trị phòng thủ đã gặp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> kiem(n);

    for (auto &[tanCong, phongThu] : kiem) {
        cin >> tanCong >> phongThu;
    }

    sort(kiem.rbegin(), kiem.rend());

    int dem = 0;
    int phongThuLonNhat = 0;

    for (auto [tanCong, phongThu] : kiem) {
        if (phongThu > phongThuLonNhat) {
            dem++;
            phongThuLonNhat = phongThu;
        }
    }

    cout << dem << '\n';

    return 0;
}
