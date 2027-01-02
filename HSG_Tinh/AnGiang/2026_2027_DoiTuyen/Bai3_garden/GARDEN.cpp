// Khu vườn - O(N * 10 * log N)
//
// Tham lam có hối lại. Duyệt các bồn từ trái sang, xét từng đơn vị đất.
//   - Một đơn vị thiếu ở i: mua với giá X, hoặc lấy một đơn vị thừa đã xét ở j,
//     tốn thêm Z * (i - j) và trả lại số tiền đã chi cho đơn vị thừa đó.
//   - Một đơn vị thừa ở i: bỏ đi với giá Y, hoặc đưa cho một đơn vị thiếu đã xét.
// Nếu đơn vị ở j đã tốn c_j thì chi phí ghép là Z * i + (-Z * j - c_j). Giữ các
// giá trị -Z * j - c_j trong một hàng đợi ưu tiên và luôn lấy giá trị nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

typedef priority_queue<long long, vector<long long>, greater<long long>> HangDoi;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, x, y, z;
    cin >> n >> x >> y >> z;

    HangDoi thieu, thua;
    long long dapAn = 0;

    // Xử lí một đơn vị ở bồn i: tự lo với giá tuLo, hoặc ghép với hàng đợi kia.
    auto xuLi = [&](long long i, long long tuLo, HangDoi &benKia, HangDoi &benNay) {
        long long chiPhi = tuLo;

        if (!benKia.empty() && benKia.top() + z * i < tuLo) {
            chiPhi = benKia.top() + z * i;
            benKia.pop();
        }

        dapAn += chiPhi;
        benNay.push(-z * i - chiPhi);
    };

    for (int i = 1; i <= n; i++) {
        int a, b;
        cin >> a >> b;

        for (int k = a; k < b; k++) xuLi(i, x, thua, thieu);
        for (int k = b; k < a; k++) xuLi(i, y, thieu, thua);
    }

    cout << dapAn << '\n';

    return 0;
}
