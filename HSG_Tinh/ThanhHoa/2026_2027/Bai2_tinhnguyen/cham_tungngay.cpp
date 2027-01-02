// Chậm: mô phỏng từng ngày bằng hàng đợi ưu tiên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, k, ngay = 0;
        cin >> n >> k;

        priority_queue<int> hang;

        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            hang.push(x);
        }

        while ((int)hang.size() >= k) {
            vector<int> chon;

            for (int i = 0; i < k; i++) {
                chon.push_back(hang.top() - 1);
                hang.pop();
            }

            for (int x : chon)
                if (x > 0) hang.push(x);

            ngay++;
        }

        cout << ngay << '\n';
    }

    return 0;
}
