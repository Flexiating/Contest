// Trâu: thử mọi cặp độ dài, dựng lại cả xâu rồi so sánh với b.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        string a, b;
        cin >> a >> b;

        size_t m = b.size();
        size_t c0 = count(a.begin(), a.end(), '0');
        size_t c1 = a.size() - c0;
        int dapAn = 0;

        for (size_t x = 1; x * c0 < m; x++) {
            for (size_t y = 1; x * c0 + y * c1 <= m; y++) {
                if (x * c0 + y * c1 != m) continue;

                // Tìm p và q ở lần xuất hiện đầu tiên
                string p, q, dung;
                size_t viTri = 0;

                for (char c : a) {
                    if (c == '0') {
                        if (p.empty()) p = b.substr(viTri, x);
                        viTri += x;
                        dung += p;
                    } else {
                        if (q.empty()) q = b.substr(viTri, y);
                        viTri += y;
                        dung += q;
                    }
                }

                if (p != q && dung == b) dapAn++;
            }
        }

        cout << dapAn << '\n';
    }

    return 0;
}
