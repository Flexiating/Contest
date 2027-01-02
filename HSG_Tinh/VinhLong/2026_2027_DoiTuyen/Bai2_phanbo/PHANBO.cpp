// Phân bổ dữ liệu - O(N log N)
//
// Một phần tử thuộc đoạn thứ j được tính j lần. Tính theo cách khác: cộng tổng cả
// dãy một lần, rồi mỗi khi bắt đầu một đoạn mới ở vị trí i >= 2 thì cộng thêm
// tổng a_i + ... + a_n. Cần chọn đúng K - 1 vị trí bắt đầu khác nhau, nên lấy
// K - 1 tổng đuôi lớn nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<long long> tongDuoi;
    long long tong = 0;

    for (int i = n; i >= 1; i--) {
        tong += a[i];
        if (i >= 2) tongDuoi.push_back(tong);
    }

    sort(tongDuoi.rbegin(), tongDuoi.rend());

    long long dapAn = tong;
    for (int i = 0; i < k - 1; i++) dapAn += tongDuoi[i];

    cout << dapAn << '\n';

    return 0;
}
