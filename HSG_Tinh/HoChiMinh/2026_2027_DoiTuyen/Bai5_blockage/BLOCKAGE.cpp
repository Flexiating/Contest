// Đặt vật cản - O((N + M) * N * M)
//
// Gọi qua[c] là tổng lớn nhất của đường đi qua ô c. Mọi đường đi cắt mỗi
// đường chéo phụ (i + j cố định) ở đúng một ô. Vì thế nếu chặn ô c thì đường
// tốt nhất còn lại là max của qua[c'] trên các ô c' khác c cùng đường chéo.
//
// Lấy một đường đi tốt nhất P. Nếu không chặn ô nào của P thì kết quả không
// giảm, nên ít nhất một ô được chặn nằm trên P. Thử từng ô ứng viên c1 trên P
// (không quá N + M - 1 ô): chặn nó, tính lại bảng qua, rồi tìm c2 tốt nhất
// nhờ hai giá trị qua lớn nhất trên mỗi đường chéo.

#include <bits/stdc++.h>
using namespace std;

const long long AM_VO_CUNG = -4e18;
const int MAX = 305;

int n, m;
long long a[MAX][MAX], toi[MAX][MAX], di[MAX][MAX];

// toi: tổng lớn nhất từ (1, 1) tới ô; di: từ ô tới (n, m). Đều tính cả ô đó.
void tinhBang() {
    for (int i = 0; i <= n + 1; i++) {
        for (int j = 0; j <= m + 1; j++) toi[i][j] = di[i][j] = AM_VO_CUNG;
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i][j] == -1) continue;

            long long truoc = (i == 1 && j == 1 ? 0 : max(toi[i - 1][j], toi[i][j - 1]));
            if (truoc >= 0) toi[i][j] = truoc + a[i][j];
        }
    }

    for (int i = n; i >= 1; i--) {
        for (int j = m; j >= 1; j--) {
            if (a[i][j] == -1) continue;

            long long sau = (i == n && j == m ? 0 : max(di[i + 1][j], di[i][j + 1]));
            if (sau >= 0) di[i][j] = sau + a[i][j];
        }
    }
}

long long qua(int i, int j) {
    if (toi[i][j] < 0 || di[i][j] < 0) return AM_VO_CUNG;

    return toi[i][j] + di[i][j] - a[i][j];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) cin >> a[i][j];
    }

    int k;
    cin >> k;

    vector<pair<int, int>> ungVien(k);
    vector<vector<bool>> laUngVien(n + 2, vector<bool>(m + 2, false));

    for (auto &[r, c] : ungVien) {
        cin >> r >> c;
        laUngVien[r][c] = true;
    }

    tinhBang();

    long long dapAn = toi[n][m];

    // Lần theo một đường đi tốt nhất.
    vector<pair<int, int>> duongDi = {{1, 1}};

    while (duongDi.back() != make_pair(n, m)) {
        auto [i, j] = duongDi.back();

        if (di[i + 1][j] >= di[i][j + 1]) duongDi.push_back({i + 1, j});
        else                              duongDi.push_back({i, j + 1});
    }

    for (auto [x, y] : duongDi) {
        if (!laUngVien[x][y]) continue;

        long long cu = a[x][y];

        a[x][y] = -1;
        tinhBang();

        // Hai giá trị lớn nhất của qua trên từng đường chéo phụ.
        vector<long long> nhat(n + m + 1, AM_VO_CUNG), nhi(n + m + 1, AM_VO_CUNG);

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                long long q = qua(i, j);

                if (q > nhat[i + j]) {
                    nhi[i + j] = nhat[i + j];
                    nhat[i + j] = q;
                } else if (q > nhi[i + j]) {
                    nhi[i + j] = q;
                }
            }
        }

        for (auto [r, c] : ungVien) {
            if (r == x && c == y) continue;

            bool laNhat = (qua(r, c) == nhat[r + c]);

            dapAn = min(dapAn, laNhat ? nhi[r + c] : nhat[r + c]);
        }

        a[x][y] = cu;
    }

    cout << max(dapAn, -1LL) << '\n';

    return 0;
}
