// Thu thập mẫu vật - lời giải trâu: thử mọi cách giao mẫu cho từng chặng.

#include <bits/stdc++.h>
using namespace std;

int n, m, kq;
long double x[205], y[205];

long double d(int i, int j) { return hypotl(x[i] - x[j], y[i] - y[j]); }

void thu(int i, vector<int> &dung, int so) {
    if (i == n - 1) { kq = max(kq, so); return; }

    thu(i + 1, dung, so);

    for (int j = 0; j < m; j++)
        if (!dung[j] && d(i, n + j) + d(n + j, i + 1) <= 2 * d(i, i + 1) + 1e-12L) {
            dung[j] = 1;
            thu(i + 1, dung, so + 1);
            dung[j] = 0;
        }
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < n + m; i++) cin >> x[i] >> y[i];
    vector<int> dung(m, 0);
    thu(0, dung, 0);
    cout << kq << '\n';
}
