// Tìm cặp số - sắp xếp và hai con trỏ, O(K log K) với K = m * n
//
// Vị trí trong bảng không quan trọng, chỉ cần hai ô khác nhau. Đưa mọi số vào một dãy rồi
// sắp tăng dần. Con trỏ trái ở số nhỏ nhất, con trỏ phải ở số lớn nhất:
//   - tổng lớn hơn S thì số bên phải không ghép được với ai nữa, lùi con trỏ phải;
//   - ngược lại ghi nhận tổng, rồi tiến con trỏ trái để thử tổng lớn hơn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    long long s;
    cin >> m >> n >> s;

    vector<long long> a(m * n);
    for (long long &x : a) cin >> x;

    sort(a.begin(), a.end());

    int trai = 0, phai = m * n - 1;
    long long dapAn = -1;

    while (trai < phai) {
        long long tong = a[trai] + a[phai];

        if (tong > s) {
            phai--;
        } else {
            dapAn = max(dapAn, tong);
            trai++;
        }
    }

    cout << dapAn << endl;

    return 0;
}
