// Di chuyển - quy hoạch động theo số tuyến, O(n^4)
//
// Thời gian các tuyến đều dương nên đường đi tốt nhất không lặp lại trạm nào, tức là dùng không quá n - 1
// tuyến. Vì vậy có thể thay k bằng min(k, n - 1).
//
// Giữa hai trạm chỉ giữ tuyến nhanh nhất. Gọi d[i][j] là thời gian ít nhất đi từ i tới j với không quá một
// số tuyến. Cho phép thêm một tuyến: d'[i][j] = min(d[i][j], min theo x của d[i][x] + t[x][j]).

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<long long>> t(n + 1, vector<long long>(n + 1, VO_CUNG));

    while (m--) {
        int a, b;
        long long thoiGian;
        cin >> a >> b >> thoiGian;
        t[a][b] = min(t[a][b], thoiGian);
    }

    int k, q;
    cin >> k >> q;
    k = min(k, n - 1);

    vector<vector<long long>> d(n + 1, vector<long long>(n + 1, VO_CUNG));
    for (int i = 1; i <= n; i++) d[i][i] = 0;

    while (k--) {
        vector<vector<long long>> moi = d;

        for (int i = 1; i <= n; i++) {
            for (int x = 1; x <= n; x++) {
                if (d[i][x] == VO_CUNG) continue;

                for (int j = 1; j <= n; j++) {
                    moi[i][j] = min(moi[i][j], d[i][x] + t[x][j]);
                }
            }
        }

        d = moi;
    }

    while (q--) {
        int c, e;
        cin >> c >> e;

        cout << (d[c][e] >= VO_CUNG ? -1 : d[c][e]) << '\n';
    }

    return 0;
}
