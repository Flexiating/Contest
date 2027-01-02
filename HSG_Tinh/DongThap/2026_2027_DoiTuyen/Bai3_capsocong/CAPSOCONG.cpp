// Cấp số cộng trên đoạn - O((N + Q) log Q)
//
// Thao tác (l, r, x, y) cộng vào vị trí i trong đoạn một lượng
//     x + (i - l) * y = (x - l * y) + i * y.
//
// Duyệt i từ trái sang. Giữ một cây Fenwick theo chỉ số thao tác, gồm những thao
// tác đang phủ i, mỗi thao tác lưu hai số: x - l * y và y. Mọi lượng cộng đều
// dương nên tổng theo thời gian tăng dần; đi dọc cây Fenwick để tìm thao tác đầu
// tiên làm tổng đạt b_i - a_i.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    vector<long long> hangSo(q + 1, 0), heSo(q + 1, 0);

    auto congVao = [&](int viTri, long long c, long long d) {
        for (int i = viTri; i <= q; i += i & -i) {
            hangSo[i] += c;
            heSo[i] += d;
        }
    };

    struct ThaoTac { int so; long long c, d; };
    vector<vector<ThaoTac>> suKien(n + 2);

    for (int k = 1; k <= q; k++) {
        long long l, r, x, y;
        cin >> l >> r >> x >> y;

        suKien[l].push_back({k, x - l * y, y});
        suKien[r + 1].push_back({k, l * y - x, -y});
    }

    for (int i = 1; i <= n; i++) {
        for (auto [k, c, d] : suKien[i]) congVao(k, c, d);

        long long canThem = b[i] - a[i];
        int viTri = 0;   // số thao tác đầu tiên mà tổng vẫn chưa đủ

        for (int buoc = 1 << 17; buoc > 0; buoc /= 2) {
            int toi = viTri + buoc;
            if (toi > q) continue;

            long long luong = hangSo[toi] + heSo[toi] * i;

            if (luong < canThem) {
                canThem -= luong;
                viTri = toi;
            }
        }

        cout << (viTri == q ? -1 : viTri + 1) << " \n"[i == n];
    }

    return 0;
}
