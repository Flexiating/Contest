// Đóng kiện hàng - chặt nhị phân kết quả, O(n log S)
//
// Với một giới hạn khối lượng X, xếp lần lượt từng món vào kiện hiện tại, chỉ mở kiện mới khi kiện đã đủ L món hoặc thêm
// món này thì vượt quá X. Cách này cho ít kiện nhất. X dùng được nếu số kiện không quá K; X càng lớn thì càng dễ, nên tìm
// được X nhỏ nhất bằng chặt nhị phân.

#include <bits/stdc++.h>
using namespace std;

int n, k, l;
vector<long long> a;

bool xepDuoc(long long gioiHan) {
    int soKien = 1, soMon = 0;
    long long tong = 0;

    for (long long x : a) {
        if (soMon == l || tong + x > gioiHan) {
            soKien++;
            soMon = 0;
            tong = 0;
        }

        soMon++;
        tong += x;
    }

    return soKien <= k;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k >> l;
    a.resize(n);
    for (long long &x : a) cin >> x;

    // Kiện nào cũng chứa được ít nhất món nặng nhất.
    long long thap = *max_element(a.begin(), a.end());
    long long cao = accumulate(a.begin(), a.end(), 0LL);

    while (thap < cao) {
        long long giua = (thap + cao) / 2;

        if (xepDuoc(giua)) cao = giua;
        else thap = giua + 1;
    }

    cout << thap << '\n';

    return 0;
}
