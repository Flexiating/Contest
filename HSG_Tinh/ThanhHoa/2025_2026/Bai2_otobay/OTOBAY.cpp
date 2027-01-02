// Ô tô bay - tham lam và mảng max tiền tố, O(n)
//
// Xe không được hạ xuống nên độ cao cuối cùng ít nhất bằng chướng ngại vật cao nhất M.
//
//   - k = 0:  bay suốt ở độ cao M.
//   - k = -1: bay ở độ cao h_1 tới khi gặp chướng ngại vật đầu tiên cao hơn h_1 thì buộc phải
//             nâng, và nâng thẳng lên M vì chỉ được nâng một lần.
//   - k = 1:  thử mọi vị trí nâng. Nếu nâng ngay trước chướng ngại vật i + 1 thì i chướng ngại
//             vật đầu bay ở độ cao max(h_1..h_i), phần còn lại bay ở độ cao M.
//
// Tổng lãng phí bằng tổng độ cao của xe trừ tổng độ cao các chướng ngại vật.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> h(n + 1);
    long long tong = 0;
    long long caoNhat = 0;

    for (int i = 1; i <= n; i++) {
        cin >> h[i];
        tong += h[i];
        caoNhat = max(caoNhat, h[i]);
    }

    long long doCaoXe = caoNhat * n;    // không nâng lần nào

    if (k == -1) {
        int i = 1;
        while (i <= n && h[i] <= h[1]) i++;

        doCaoXe = h[1] * (i - 1) + caoNhat * (n - i + 1);
    }

    if (k == 1) {
        long long caoDau = 0;

        for (int i = 1; i <= n; i++) {
            caoDau = max(caoDau, h[i]);
            doCaoXe = min(doCaoXe, caoDau * i + caoNhat * (n - i));
        }
    }

    cout << doCaoXe - tong << endl;

    return 0;
}
