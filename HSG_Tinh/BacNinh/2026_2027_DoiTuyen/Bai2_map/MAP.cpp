// So khớp bản đồ - thử mọi độ lệch và tìm hình chữ nhật lớn nhất, O(T * M^2 * N^2)
//
// Hai hình chữ nhật giống nhau có thể nằm ở hai vị trí khác nhau trong hai bản đồ. Cố định độ lệch (dx, dy): ô (i, j) của A
// được so với ô (i + dx, j + dy) của B. Với độ lệch này, đánh dấu các ô giống nhau trong phần chung rồi tìm hình chữ nhật
// lớn nhất toàn ô đánh dấu: với mỗi hàng, giữ chiều cao của từng cột và dùng ngăn xếp đơn điệu.
//
// Hai cách bỏ bớt việc thừa:
//   - phần chung có diện tích không lớn hơn kết quả hiện có thì bỏ qua độ lệch này;
//   - cột cao nhất nhân với bề rộng phần chung không lớn hơn kết quả hiện có thì bỏ qua hàng này.

#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 105;

int ketQua;

void xetBieuDo(const unsigned char *cao, int rong) {
    static int viTri[MAX_N], chieuCao[MAX_N];
    int dinh = 0;

    for (int j = 0; j <= rong; j++) {
        int h = j < rong ? cao[j] : 0;
        int batDau = j;

        while (dinh > 0 && chieuCao[dinh - 1] >= h) {
            dinh--;
            batDau = viTri[dinh];
            ketQua = max(ketQua, chieuCao[dinh] * (j - batDau));
        }

        viTri[dinh] = batDau;
        chieuCao[dinh] = h;
        dinh++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int m, n;
        cin >> m >> n;

        vector<string> a(m), b(m);
        for (string &s : a) cin >> s;
        for (string &s : b) cin >> s;

        // Xét các độ lệch nhỏ trước vì phần chung của chúng lớn hơn.
        vector<pair<int, int>> doLech;
        for (int dx = 1 - m; dx < m; dx++) {
            for (int dy = 1 - n; dy < n; dy++) doLech.push_back({dx, dy});
        }

        auto dienTich = [&](pair<int, int> d) { return (m - abs(d.first)) * (n - abs(d.second)); };
        sort(doLech.begin(), doLech.end(), [&](auto x, auto y) { return dienTich(x) > dienTich(y); });

        ketQua = 0;

        for (auto d : doLech) {
            if (dienTich(d) <= ketQua) break;

            auto [dx, dy] = d;
            int hangA = max(0, -dx), hangB = max(0, dx);
            int cotA = max(0, -dy), cotB = max(0, dy);
            int soHang = m - abs(dx), rong = n - abs(dy);

            unsigned char cao[MAX_N] = {};

            for (int i = 0; i < soHang; i++) {
                const char *x = a[hangA + i].data() + cotA;
                const char *y = b[hangB + i].data() + cotB;

                unsigned char caoNhat = 0;
                for (int j = 0; j < rong; j++) {
                    cao[j] = x[j] == y[j] ? cao[j] + 1 : 0;
                    caoNhat = max(caoNhat, cao[j]);
                }

                if (caoNhat * rong > ketQua) xetBieuDo(cao, rong);
            }
        }

        cout << ketQua << '\n';
    }

    return 0;
}
