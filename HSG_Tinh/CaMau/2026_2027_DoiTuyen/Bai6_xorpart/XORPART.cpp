// Phân hoạch xor - O(K * N * 30)
//
// Gọi X[j] là xor của j số đầu, f[i][j] là số cách chia j số đầu thành i đoạn hợp
// lệ. Đoạn cuối từ p + 1 tới j có xor là X[p] ^ X[j], nên
//     f[i][j] = tổng f[i - 1][p], với p < j và l_i <= (X[p] ^ X[j]) <= r_i.
//
// Cây nhị phân (trie) chứa các X[p], mỗi nút giữ tổng f[i - 1][p] của các số
// trong nút. Hàm nhoHon(y, can) tính tổng trên các x có (x ^ y) < can; đáp án là
// nhoHon(y, r_i + 1) - nhoHon(y, l_i). Cây dựng một lần, mỗi lượt i chỉ xoá tổng.

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;
const int SO_BIT = 30;   // 10^9 + 1 < 2^30

vector<array<int, 2>> con;
vector<int> tong;

void themSo(int x, int giaTri) {
    int nut = 0;

    for (int b = SO_BIT - 1; b >= 0; b--) {
        int c = x >> b & 1;

        if (con[nut][c] == 0) {
            con[nut][c] = con.size();
            con.push_back({0, 0});
            tong.push_back(0);
        }

        nut = con[nut][c];
        tong[nut] = (tong[nut] + giaTri) % MOD;
    }
}

long long nhoHon(int y, int can) {
    long long kq = 0;
    int nut = 0;

    for (int b = SO_BIT - 1; b >= 0; b--) {
        int bitY = y >> b & 1, bitCan = can >> b & 1;

        // Nếu bit của can là 1 thì các x có (x ^ y) mang bit 0 ở đây đều nhỏ hơn.
        if (bitCan == 1 && con[nut][bitY]) kq += tong[con[nut][bitY]];

        nut = con[nut][bitY ^ bitCan];
        if (nut == 0) break;
    }

    return kq;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> x(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> x[i];
        x[i] ^= x[i - 1];
    }

    con.push_back({0, 0});
    tong.push_back(0);

    vector<int> f(n + 1, 0);
    f[0] = 1;

    for (int i = 1; i <= k; i++) {
        int l, r;
        cin >> l >> r;

        fill(tong.begin(), tong.end(), 0);
        vector<int> moi(n + 1, 0);

        for (int j = 1; j <= n; j++) {
            themSo(x[j - 1], f[j - 1]);

            long long soCach = nhoHon(x[j], r + 1) - nhoHon(x[j], l);
            moi[j] = (soCach % MOD + MOD) % MOD;
        }

        f = moi;
    }

    cout << f[n] << '\n';

    return 0;
}
