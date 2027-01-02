// Đội tình nguyện viên - tìm kiếm nhị phân theo số ngày, O(n log)
//
// Tổ chức được D ngày khi và chỉ khi
//     min(a_1, D) + min(a_2, D) + ... + min(a_n, D) >= k * D.
// Mỗi người làm không quá D ngày, và khi tổng đủ lớn thì luôn xếp được lịch: điền lần lượt
// từng người vào bảng D cột, hết cột cuối thì quay lại cột đầu.
//
// Nếu D ngày làm được thì D - 1 ngày cũng làm được, nên tìm kiếm nhị phân.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long n, k, tong = 0;
        cin >> n >> k;

        vector<long long> a(n);

        for (long long &x : a) {
            cin >> x;
            tong += x;
        }

        long long duoc = 0, khong = tong / k + 1;

        while (khong - duoc > 1) {
            long long ngay = (duoc + khong) / 2;
            long long du = 0;

            for (long long x : a) du += min(x, ngay);

            if (du >= k * ngay)
                duoc = ngay;
            else
                khong = ngay;
        }

        cout << duoc << '\n';
    }

    return 0;
}
