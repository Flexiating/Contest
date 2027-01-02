// Ngăn xếp - dãy con tăng dài nhất, O(N log N)
//
// Sắp các cuốn sách theo thứ tự xếp vào. Một ngăn xếp được phép chứa các cuốn có thứ tự lấy ra
// giảm dần. Vậy cần chia dãy thứ tự lấy ra thành ít nhất các dãy con giảm.
//
// Hai cuốn tạo thành cặp tăng thì không thể ở chung một ngăn, nên số ngăn ít nhất bằng độ dài
// dãy con tăng dài nhất (định lí Dilworth).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n), b(n);
        for (int &x : a) cin >> x;
        for (int &x : b) cin >> x;

        // layRa[t] là thứ tự lấy ra của cuốn được xếp vào thứ t
        vector<int> layRa(n + 1);
        for (int i = 0; i < n; i++) layRa[a[i]] = b[i];

        vector<int> duoi;    // duoi[d] là số cuối nhỏ nhất của dãy con tăng dài d + 1

        for (int t = 1; t <= n; t++) {
            auto it = lower_bound(duoi.begin(), duoi.end(), layRa[t]);

            if (it == duoi.end()) {
                duoi.push_back(layRa[t]);
            } else {
                *it = layRa[t];
            }
        }

        cout << duoi.size() << '\n';
    }

    return 0;
}
