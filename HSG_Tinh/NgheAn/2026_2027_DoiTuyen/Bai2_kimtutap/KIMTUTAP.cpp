// Kim tự tháp hai màu - xây từng tầng bằng bitset, O(N^3 / 64 + Q)
//
// Lưu mỗi hàng của một tầng bằng một bitset. Với hai hàng kề nhau A (hàng x) và B (hàng
// x + 1), khối mới ở cột y có bốn khối dưới là A[y], A[y + 1], B[y], B[y + 1]. Khối mới đen khi
//     A[y] = B[y + 1],  A[y + 1] = B[y]  và  A[y] khác B[y].
// Cả hàng được tính cùng lúc bằng các phép toán trên bit.
//
// Các truy vấn được trả lời khi xây tới tầng tương ứng.

#include <bits/stdc++.h>
using namespace std;

const int N = 1500;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<bitset<N>> tang(n);

    for (int x = 0; x < n; x++) {
        string s;
        cin >> s;

        for (int y = 0; y < n; y++) tang[x][y] = s[y] == '1';
    }

    vector<vector<array<int, 3>>> theoTang(n);

    for (int id = 0; id < q; id++) {
        int h, x, y;
        cin >> h >> x >> y;
        theoTang[h].push_back({x, y, id});
    }

    vector<char> dapAn(q);

    for (int h = 1; h < n; h++) {
        for (int x = 0; x < n - h; x++) {
            const bitset<N> &a = tang[x], &b = tang[x + 1];
            tang[x] = ~(a ^ (b >> 1)) & ~((a >> 1) ^ b) & (a ^ b);
        }

        for (auto [x, y, id] : theoTang[h]) dapAn[id] = tang[x][y] ? '1' : '0';
    }

    for (char c : dapAn) cout << c << '\n';

    return 0;
}
