// Hành trình thu nhận - quy hoạch động theo số chặng với bảng thưa, O(K * n log n)
//
// Gọi f[c][j] là tổng thưởng lớn nhất khi đi đúng c chặng và đang ở trạm j. Chặng cuối đi từ trạm i có vị trí trong đoạn
// [x_j - R_j, x_j - L_j]. Vì các trạm xếp tăng dần, các i này là một đoạn liên tiếp, tìm trước bằng tìm kiếm nhị phân.
//
// Với mỗi c, dựng bảng thưa trên f[c - 1] để lấy giá trị lớn nhất trong đoạn. Đáp án là giá trị lớn nhất của f[c][n].

#include <bits/stdc++.h>
using namespace std;

const long long KHONG_DEN = -1;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> x(n), a(n);
    for (long long &v : x) cin >> v;
    for (long long &v : a) cin >> v;

    // Trạm j đi được từ các trạm tu[j], ..., den[j] - 1.
    vector<int> tu(n), den(n);
    for (int j = 1; j < n; j++) {
        long long l, r;
        cin >> l >> r;

        tu[j] = lower_bound(x.begin(), x.end(), x[j] - r) - x.begin();
        den[j] = upper_bound(x.begin(), x.end(), x[j] - l) - x.begin();
    }

    vector<int> logarit(n + 1, 0);
    for (int i = 2; i <= n; i++) logarit[i] = logarit[i / 2] + 1;

    vector<vector<long long>> bang(logarit[n] + 1, vector<long long>(n, KHONG_DEN));
    bang[0][0] = 0;

    long long ketQua = -1;

    for (int chang = 1; chang <= k; chang++) {
        for (int b = 1; b <= logarit[n]; b++) {
            for (int i = 0; i + (1 << b) <= n; i++) {
                bang[b][i] = max(bang[b - 1][i], bang[b - 1][i + (1 << (b - 1))]);
            }
        }

        vector<long long> f(n, KHONG_DEN);
        for (int j = 1; j < n; j++) {
            if (tu[j] >= den[j]) continue;

            int b = logarit[den[j] - tu[j]];
            long long tot = max(bang[b][tu[j]], bang[b][den[j] - (1 << b)]);

            if (tot != KHONG_DEN) f[j] = tot + a[j];
        }

        ketQua = max(ketQua, f[n - 1]);
        bang[0] = f;
    }

    cout << ketQua << '\n';

    return 0;
}
