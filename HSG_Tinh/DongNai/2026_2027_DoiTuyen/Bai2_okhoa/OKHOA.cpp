// Ổ khoá số - O(M^2 * (N + 2^M))
//
// Thời gian chuyển từ cấu hình này sang cấu hình kia là tổng trên từng vòng,
// mỗi vòng quay theo chiều ngắn hơn. Đây là bài toán người du lịch: xuất phát
// từ 00...0, đi qua đủ M cấu hình và kết thúc ở cấu hình thứ M.
//
// f[tap][i]: thời gian ít nhất để đã qua các cấu hình trong tap và đang ở i.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<string> s(m + 1);
    for (int i = 0; i < m; i++) cin >> s[i];
    s[m] = string(n, '0');   // cấu hình ban đầu

    vector<vector<int>> d(m + 1, vector<int>(m + 1, 0));

    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= m; j++) {
            for (int k = 0; k < n; k++) {
                int lech = abs(s[i][k] - s[j][k]);

                d[i][j] += min(lech, 10 - lech);
            }
        }
    }

    const int VO_CUNG = 1e9;
    vector<vector<int>> f(1 << m, vector<int>(m, VO_CUNG));

    for (int i = 0; i < m; i++) f[1 << i][i] = d[m][i];

    for (int tap = 1; tap < (1 << m); tap++) {
        for (int i = 0; i < m; i++) {
            if (f[tap][i] == VO_CUNG) continue;

            for (int j = 0; j < m; j++) {
                if (tap >> j & 1) continue;

                int &moi = f[tap | 1 << j][j];
                moi = min(moi, f[tap][i] + d[i][j]);
            }
        }
    }

    cout << f[(1 << m) - 1][m - 1] << '\n';

    return 0;
}
