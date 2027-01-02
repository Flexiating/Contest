// Du lịch - quy hoạch động trạng thái, O(2^N N^2)
//
// f[tap][i] là chi phí nhỏ nhất khi đã ghé đúng các điểm trong tap và đang đứng ở điểm i.
// Hành trình bắt đầu ở điểm bất kì và không phải quay về.

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 1e18;

int main() {
    int n;
    cin >> n;

    vector<vector<long long>> c(n, vector<long long>(n));

    for (auto &hang : c) {
        for (long long &x : hang) cin >> x;
    }

    vector<vector<long long>> f(1 << n, vector<long long>(n, VO_CUNG));
    for (int i = 0; i < n; i++) f[1 << i][i] = 0;

    for (int tap = 1; tap < (1 << n); tap++) {
        for (int i = 0; i < n; i++) {
            if (f[tap][i] == VO_CUNG) continue;

            for (int j = 0; j < n; j++) {
                if (tap >> j & 1) continue;

                long long &dich = f[tap | (1 << j)][j];
                dich = min(dich, f[tap][i] + c[i][j]);
            }
        }
    }

    cout << *min_element(f.back().begin(), f.back().end()) << endl;

    return 0;
}
