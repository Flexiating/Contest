// Dãy số - sắp xếp và hai con trỏ, O(m log m + n log n + k (m + n))
//
// Sắp cả hai dãy tăng dần. Với mỗi câu hỏi s, cho i chạy từ đầu dãy x và j chạy từ cuối dãy y:
//   - tổng nhỏ hơn s thì tăng i;
//   - tổng lớn hơn s thì giảm j;
//   - bằng s thì kết quả là 0.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n, k;
    cin >> m >> n >> k;

    vector<long long> x(m), y(n);
    for (long long &v : x) cin >> v;
    for (long long &v : y) cin >> v;

    sort(x.begin(), x.end());
    sort(y.begin(), y.end());

    while (k--) {
        long long s;
        cin >> s;

        long long totNhat = LLONG_MAX;
        int i = 0;
        int j = n - 1;

        while (i < m && j >= 0 && totNhat > 0) {
            long long lech = x[i] + y[j] - s;
            totNhat = min(totNhat, llabs(lech));

            if (lech < 0) {
                i++;
            } else {
                j--;
            }
        }

        cout << totNhat << '\n';
    }

    return 0;
}
