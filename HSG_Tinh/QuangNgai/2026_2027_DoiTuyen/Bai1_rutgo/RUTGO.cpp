// Rút gỗ - trò chơi Sprague-Grundy, O(n log a)
//
// Từ đống x que, sau một lượt còn lại từ x - x / 2 tới x - 1 que. Tính các giá trị Grundy nhỏ bằng tay thì thấy:
//   - x chẵn: g(x) = x / 2;
//   - x lẻ: g(x) = g((x - 1) / 2).
// Chứng minh bằng quy nạp: các đống đi tới được là một đoạn số liên tiếp, giá trị của chúng phủ đúng 0, 1, ..., g(x) - 1 và
// không có g(x).
//
// Người đi trước thắng khi XOR của các giá trị Grundy khác 0.

#include <bits/stdc++.h>
using namespace std;

long long grundy(long long x) {
    while (x % 2 == 1) x /= 2;
    return x / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        int n;
        cin >> n;

        long long tong = 0;
        for (int i = 0; i < n; i++) {
            long long a;
            cin >> a;
            tong ^= grundy(a);
        }

        cout << (tong != 0 ? 'A' : 'B') << '\n';
    }

    return 0;
}
