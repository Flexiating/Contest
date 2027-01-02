// Cứu trợ lũ lụt - tham lam và nhảy nhị phân, O((N + Q) log N)
//
// Khi đã phủ hết các điểm nguyên tới r, điểm cần phủ tiếp theo là r + 1. Nên chọn
// đoạn có L <= r + 1 mà R lớn nhất. Sắp các đoạn theo L, bước tốt nhất từ mỗi đoạn
// là cố định, nên tính sẵn kết quả sau 1, 2, 4, 8, ... bước.

#include <bits/stdc++.h>
using namespace std;

const int SO_TANG = 18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> doan(n);
    for (auto &[l, r] : doan) cin >> l >> r;

    sort(doan.begin(), doan.end());

    // xaNhat[i]: đoạn có R lớn nhất trong các đoạn 0..i.
    vector<int> xaNhat(n);

    for (int i = 0; i < n; i++) {
        xaNhat[i] = i;
        if (i > 0 && doan[xaNhat[i - 1]].second >= doan[i].second) xaNhat[i] = xaNhat[i - 1];
    }

    // Đoạn tốt nhất để phủ điểm x (có L <= x và R lớn nhất), hoặc -1 nếu không có L <= x.
    auto chonDoan = [&](int x) {
        int i = upper_bound(doan.begin(), doan.end(), make_pair(x, INT_MAX)) - doan.begin();
        return i == 0 ? -1 : xaNhat[i - 1];
    };

    vector<vector<int>> nhay(SO_TANG, vector<int>(n));

    for (int i = 0; i < n; i++) nhay[0][i] = chonDoan(doan[i].second + 1);

    for (int t = 1; t < SO_TANG; t++) {
        for (int i = 0; i < n; i++) nhay[t][i] = nhay[t - 1][nhay[t - 1][i]];
    }

    int q;
    cin >> q;

    while (q--) {
        int a, b;
        cin >> a >> b;

        int i = chonDoan(a);

        if (i == -1 || doan[i].second < a) {
            cout << -1 << '\n';
            continue;
        }

        int soDoan = 1;

        // Nhảy xa nhất có thể mà vẫn chưa tới b.
        for (int t = SO_TANG - 1; t >= 0; t--) {
            if (doan[i].second < b && doan[nhay[t][i]].second < b) {
                i = nhay[t][i];
                soDoan += 1 << t;
            }
        }

        if (doan[i].second < b) {
            i = nhay[0][i];
            soDoan++;
        }

        cout << (doan[i].second >= b ? soDoan : -1) << '\n';
    }

    return 0;
}
