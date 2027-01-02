// Vườn Thiền - loang theo các ô vuông 2 x 2, O(NM)
//
// Mọi thành phần cát đều là hình chữ nhật khi và chỉ khi không có ô vuông 2 x 2 nào gồm đúng ba ô cát
// và một ô đá. Gặp ô vuông như vậy thì buộc phải đổi ô đá còn lại thành cát.
//
// Mỗi lần có một ô đá thành cát, chỉ bốn ô vuông 2 x 2 chứa nó bị ảnh hưởng, nên kiểm tra lại bốn
// ô vuông đó. Mọi lần đổi đều bắt buộc, vì vậy số ô đổi là ít nhất và kết quả là duy nhất.

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<string> luoi;
vector<pair<int, int>> choXet;    // góc trên trái của các ô vuông cần kiểm tra

void kiemTra(int x, int y) {
    if (x < 0 || y < 0 || x + 1 >= n || y + 1 >= m) return;

    int soCat = 0;
    int dx = 0, dy = 0;

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (luoi[x + i][y + j] == '.') {
                soCat++;
            } else {
                dx = x + i;
                dy = y + j;
            }
        }
    }

    if (soCat != 3) return;

    luoi[dx][dy] = '.';

    for (int i = -1; i <= 0; i++) {
        for (int j = -1; j <= 0; j++) choXet.push_back({dx + i, dy + j});
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    luoi.resize(n);
    for (string &dong : luoi) cin >> dong;

    for (int x = 0; x + 1 < n; x++) {
        for (int y = 0; y + 1 < m; y++) {
            kiemTra(x, y);

            while (!choXet.empty()) {
                auto [u, v] = choXet.back();
                choXet.pop_back();
                kiemTra(u, v);
            }
        }
    }

    for (const string &dong : luoi) cout << dong << '\n';

    return 0;
}
