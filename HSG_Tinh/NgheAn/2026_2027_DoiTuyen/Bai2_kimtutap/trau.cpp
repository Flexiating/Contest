// Lời giải trâu: với mỗi truy vấn, xây lại phần kim tự tháp bên dưới khối được hỏi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<string> day(n);
    for (string &s : day) cin >> s;

    while (q--) {
        int h, x, y;
        cin >> h >> x >> y;

        vector<vector<int>> t(h + 1, vector<int>(h + 1));
        for (int i = 0; i <= h; i++)
            for (int j = 0; j <= h; j++) t[i][j] = day[x + i][y + j] - '0';

        for (int k = h; k >= 1; k--) {
            for (int i = 0; i < k; i++) {
                for (int j = 0; j < k; j++) {
                    int a = t[i][j], b = t[i][j + 1], c = t[i + 1][j], d = t[i + 1][j + 1];
                    t[i][j] = a == d && b == c && a != b;
                }
            }
        }

        cout << t[0][0] << '\n';
    }

    return 0;
}
