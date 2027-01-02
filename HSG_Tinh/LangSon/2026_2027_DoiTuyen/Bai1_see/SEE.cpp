// Nhìn thấy nhau - ngăn xếp đơn điệu, O(n)
//
// Hai học sinh cùng chiều cao nhìn thấy nhau khi giữa họ không có ai cao hơn. Vì vậy các học sinh cùng chiều cao chia thành
// các nhóm, bị tách ra bởi những người cao hơn; trong một nhóm ai cũng nhìn thấy nhau. Kết quả của mỗi người là số người
// trong nhóm trừ 1.
//
// Ngăn xếp giữ các nhóm đang mở với chiều cao giảm dần. Học sinh mới đóng mọi nhóm thấp hơn, rồi vào nhóm cùng chiều cao nếu
// nhóm đó đang mở, nếu không thì mở nhóm mới.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        int n;
        cin >> n;

        vector<int> nhom(n), soNguoi;
        vector<pair<int, int>> nganXep;   // (chiều cao, số hiệu nhóm)

        for (int i = 0; i < n; i++) {
            int h;
            cin >> h;

            while (!nganXep.empty() && nganXep.back().first < h) nganXep.pop_back();

            if (nganXep.empty() || nganXep.back().first > h) {
                nganXep.push_back({h, (int)soNguoi.size()});
                soNguoi.push_back(0);
            }

            nhom[i] = nganXep.back().second;
            soNguoi[nhom[i]]++;
        }

        for (int i = 0; i < n; i++) cout << soNguoi[nhom[i]] - 1 << " \n"[i == n - 1];
    }

    return 0;
}
