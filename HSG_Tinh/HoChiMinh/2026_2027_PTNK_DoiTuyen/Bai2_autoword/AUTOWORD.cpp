// AUTOWORD - O(N * 26 * tổng độ dài)
//
// Dựng automat Aho-Corasick từ các từ cấm. Mỗi trạng thái là phần đuôi dài nhất của
// xâu đang viết mà trùng với đầu của một từ cấm. Trạng thái xấu là trạng thái có
// một đuôi là từ cấm trọn vẹn. Đếm số cách đi N bước không vào trạng thái xấu.

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int, 26>> sang(1);
    vector<bool> xau(1, false);
    sang[0].fill(0);

    for (int i = 0; i < m; i++) {
        string tu;
        cin >> tu;

        int nut = 0;

        for (char c : tu) {
            if (sang[nut][c - 'a'] == 0) {
                sang[nut][c - 'a'] = sang.size();
                sang.push_back({});
                xau.push_back(false);
            }

            nut = sang[nut][c - 'a'];
        }

        xau[nut] = true;
    }

    int soNut = sang.size();
    vector<int> lui(soNut, 0);   // trạng thái ứng với đuôi ngắn hơn kế tiếp
    queue<int> hang;

    for (int c = 0; c < 26; c++) {
        if (sang[0][c] != 0) hang.push(sang[0][c]);
    }

    while (!hang.empty()) {
        int u = hang.front();
        hang.pop();

        if (xau[lui[u]]) xau[u] = true;

        for (int c = 0; c < 26; c++) {
            int v = sang[u][c];

            if (v != 0) {
                lui[v] = sang[lui[u]][c];
                hang.push(v);
            } else {
                sang[u][c] = sang[lui[u]][c];
            }
        }
    }

    vector<int> soCach(soNut, 0);
    soCach[0] = 1;

    for (int buoc = 0; buoc < n; buoc++) {
        vector<int> moi(soNut, 0);

        for (int u = 0; u < soNut; u++) {
            if (soCach[u] == 0) continue;

            for (int v : sang[u]) {
                if (!xau[v]) moi[v] = (moi[v] + soCach[u]) % MOD;
            }
        }

        soCach = moi;
    }

    int dapAn = 0;
    for (int x : soCach) dapAn = (dapAn + x) % MOD;

    cout << dapAn << '\n';

    return 0;
}
