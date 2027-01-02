// Đèn lưới - O(M * N + Q)
//
// Dùng mảng hiệu hai chiều theo phép xor: để đảo hình chữ nhật (x, y) - (u, v) chỉ
// cần đảo bốn ô ở góc. Sau khi lấy xor dồn theo hàng và theo cột, mỗi ô cho biết
// đèn đã bị đảo số lần lẻ hay chẵn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n, q;
    cin >> m >> n >> q;

    vector<vector<char>> dao(m + 2, vector<char>(n + 2, 0));

    while (q--) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;

        dao[x][y] ^= 1;
        dao[x][v + 1] ^= 1;
        dao[u + 1][y] ^= 1;
        dao[u + 1][v + 1] ^= 1;
    }

    int dapAn = 0;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            dao[i][j] ^= dao[i - 1][j] ^ dao[i][j - 1] ^ dao[i - 1][j - 1];

            dapAn += dao[i][j];
        }
    }

    cout << dapAn << '\n';

    return 0;
}
