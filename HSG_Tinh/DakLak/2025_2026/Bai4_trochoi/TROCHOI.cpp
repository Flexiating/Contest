// Trò chơi - hàng đợi ưu tiên, O(n log n)
//
// Giả sử Nam dừng sau trò chơi thứ i. Xem giới thiệu cả i trò tốn i * b, chơi thay cho xem một trò tốn thêm
// a - b. Vậy trong i trò đầu được chơi nhiều nhất (t - i * b) / (a - b) trò, và nên chơi các trò hấp dẫn nhất.
//
// Khi i tăng, số trò được chơi chỉ giảm. Dùng hàng đợi ưu tiên giữ các trò đang được chọn: thêm trò i vào, rồi
// bỏ dần trò kém hấp dẫn nhất khi số trò vượt quá mức cho phép. Một trò đã bị bỏ thì không bao giờ cần lại.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, t, a, b;
    cin >> n >> t >> a >> b;

    priority_queue<long long, vector<long long>, greater<long long>> dangChon;
    long long tong = 0;
    long long dapAn = 0;

    for (long long i = 1; i <= n && i * b <= t; i++) {
        long long k;
        cin >> k;

        dangChon.push(k);
        tong += k;

        long long toiDa = (t - i * b) / (a - b);

        while ((long long)dangChon.size() > toiDa) {
            tong -= dangChon.top();
            dangChon.pop();
        }

        dapAn = max(dapAn, tong);
    }

    cout << dapAn << endl;

    return 0;
}
