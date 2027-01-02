// Số chia hết - O(N * 7 + Q * (9 log N + 168))
//
// Các A_i không quá 1000 nên chỉ có thừa số nguyên tố nhỏ hơn 1000 (168 số).
// Với mỗi số nguyên tố p, ghi lại các vị trí có p trong phân tích và tổng dồn
// số mũ. Với truy vấn X: phân tích X theo 168 số nguyên tố đó; nếu còn thừa số
// lớn hơn 1000 thì chỉ đúng khi đoạn có số 0. Ngược lại, với mỗi p của X, đếm
// số mũ của p trong đoạn [L, R] bằng tìm kiếm nhị phân.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> nguyenTo;

    for (int i = 2; i < 1000; i++) {
        bool ok = true;

        for (int p : nguyenTo) {
            if (i % p == 0) ok = false;
        }

        if (ok) nguyenTo.push_back(i);
    }

    int soP = nguyenTo.size();

    int n;
    cin >> n;

    // viTri[t]: các vị trí có số nguyên tố thứ t; soMu[t]: tổng dồn số mũ
    vector<vector<int>> viTri(soP), soMu(soP, vector<int>(1, 0));
    vector<int> soKhong(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;

        soKhong[i] = soKhong[i - 1] + (a == 0);

        for (int t = 0; t < soP && a > 1; t++) {
            int mu = 0;

            while (a % nguyenTo[t] == 0) {
                a /= nguyenTo[t];
                mu++;
            }

            if (mu > 0) {
                viTri[t].push_back(i);
                soMu[t].push_back(soMu[t].back() + mu);
            }
        }
    }

    int q, dapAn = 0;
    cin >> q;

    while (q--) {
        int x, l, r;
        cin >> x >> l >> r;

        if (soKhong[r] > soKhong[l - 1]) {   // tích bằng 0, chia hết cho mọi X
            dapAn++;
            continue;
        }

        bool chiaHet = true;

        for (int t = 0; t < soP && x > 1 && chiaHet; t++) {
            int can = 0;

            while (x % nguyenTo[t] == 0) {
                x /= nguyenTo[t];
                can++;
            }

            if (can == 0) continue;

            auto &v = viTri[t];
            int dau = lower_bound(v.begin(), v.end(), l) - v.begin();
            int cuoi = upper_bound(v.begin(), v.end(), r) - v.begin();

            chiaHet = (soMu[t][cuoi] - soMu[t][dau] >= can);
        }

        if (chiaHet && x == 1) dapAn++;
    }

    cout << dapAn << '\n';

    return 0;
}
