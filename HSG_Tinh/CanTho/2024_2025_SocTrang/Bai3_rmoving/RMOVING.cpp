// Di chuyển robot trong kho - tìm kiếm theo chiều rộng, O(m * n)
//
// Vị trí của robot được xác định bởi ô góc trên trái. Vị trí là hợp lệ nếu cả hình
// chữ nhật nằm trong kho và không đè lên kiện hàng (kiểm tra bằng tổng hai chiều).
//
// Với mỗi vị trí hợp lệ và mỗi hướng, tính sẵn nơi robot dừng: nếu vị trí kế tiếp hợp
// lệ thì nơi dừng giống của vị trí đó; nếu bị kiện hàng chặn thì dừng tại chỗ; nếu đã
// sát mép kho thì robot ra được ngoài.

#include <bits/stdc++.h>
using namespace std;

const int RA_NGOAI = -1;
const int DX[4] = {-1, 1, 0, 0};
const int DY[4] = {0, 0, -1, 1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    vector<string> kho(m);
    for (string &dong : kho) cin >> dong;

    // Tìm hình chữ nhật của robot và đếm kiện hàng theo tổng hai chiều.
    int x1 = m, y1 = n, x2 = -1, y2 = -1;
    vector<vector<int>> tong(m + 1, vector<int>(n + 1, 0));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (kho[i][j] == 'R') {
                x1 = min(x1, i);
                y1 = min(y1, j);
                x2 = max(x2, i);
                y2 = max(y2, j);
            }

            tong[i + 1][j + 1] = tong[i][j + 1] + tong[i + 1][j] - tong[i][j] + (kho[i][j] == '#');
        }
    }

    int cao = x2 - x1 + 1, rong = y2 - y1 + 1;
    int soDong = m - cao + 1, soCot = n - rong + 1;    // số vị trí của góc trên trái

    auto hopLe = [&](int x, int y) {
        return tong[x + cao][y + rong] - tong[x][y + rong] - tong[x + cao][y] + tong[x][y] == 0;
    };

    // dung[huong][x * soCot + y]: nơi robot dừng.
    vector<vector<int>> dung(4, vector<int>(soDong * soCot));

    for (int huong = 0; huong < 4; huong++) {
        // Đi xuống hoặc sang phải thì tính từ vị trí lớn trước, còn lại tính từ nhỏ trước.
        bool nguoc = (DX[huong] + DY[huong] > 0);

        for (int t = 0; t < soDong * soCot; t++) {
            int o = (nguoc ? soDong * soCot - 1 - t : t);
            int x = o / soCot, y = o % soCot;
            int u = x + DX[huong], v = y + DY[huong];

            if (u < 0 || u >= soDong || v < 0 || v >= soCot) dung[huong][o] = RA_NGOAI;
            else if (hopLe(u, v)) dung[huong][o] = dung[huong][u * soCot + v];
            else dung[huong][o] = o;
        }
    }

    vector<int> soLenh(soDong * soCot, -1);
    queue<int> hangDoi;
    int dau = x1 * soCot + y1;

    soLenh[dau] = 0;
    hangDoi.push(dau);

    while (!hangDoi.empty()) {
        int o = hangDoi.front();
        hangDoi.pop();

        for (int huong = 0; huong < 4; huong++) {
            int toi = dung[huong][o];

            if (toi == RA_NGOAI) {
                cout << soLenh[o] + 1 << endl;
                return 0;
            }

            if (soLenh[toi] == -1) {
                soLenh[toi] = soLenh[o] + 1;
                hangDoi.push(toi);
            }
        }
    }

    cout << -1 << endl;

    return 0;
}
