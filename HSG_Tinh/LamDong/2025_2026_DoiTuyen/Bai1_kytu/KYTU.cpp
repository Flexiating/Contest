// Thay kí tự - băm xâu, O(|a| + |b|)
//
// Nếu p dài x và q dài y thì c0 * x + c1 * y = |b|, với c0, c1 là số lần xuất hiện của 0 và 1 trong a.
// Gọi kí tự xuất hiện nhiều hơn là kí tự chính. Thử mọi độ dài của xâu thay cho kí tự chính, độ dài còn lại
// tính được ngay. Số cách thử không quá |b| / (|a| / 2), mỗi cách kiểm tra trong O(|a|) bằng cách so sánh mã
// băm của các đoạn của b, nên tổng cộng O(|b|).

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

const ull MOD = (1ULL << 61) - 1;

ull nhan(ull a, ull b) {
    __uint128_t t = (__uint128_t)a * b;
    ull r = (ull)(t & MOD) + (ull)(t >> 61);

    return r >= MOD ? r - MOD : r;
}

vector<ull> muCoSo, bam;

ull maBam(int dau, int doDai) {
    ull r = bam[dau + doDai] + MOD - nhan(bam[dau], muCoSo[doDai]);

    return r >= MOD ? r - MOD : r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    ull coSo = rng() % (MOD - 1000) + 500;

    int T;
    cin >> T;

    while (T--) {
        string a, b;
        cin >> a >> b;

        int n = a.size();
        int m = b.size();

        while ((int)muCoSo.size() <= m) {
            muCoSo.push_back(muCoSo.empty() ? 1 : nhan(muCoSo.back(), coSo));
        }

        bam.assign(m + 1, 0);

        for (int i = 0; i < m; i++) {
            bam[i + 1] = nhan(bam[i], coSo) + b[i];
            if (bam[i + 1] >= MOD) bam[i + 1] -= MOD;
        }

        int dem[2] = {0, 0};
        for (char c : a) dem[c - '0']++;

        int chinh = dem[0] >= dem[1] ? 0 : 1;
        int dapAn = 0;

        for (int x = 1; (long long)x * dem[chinh] < m; x++) {
            int conLai = m - x * dem[chinh];
            if (conLai % dem[1 - chinh] != 0) continue;

            int doDai[2];
            doDai[chinh] = x;
            doDai[1 - chinh] = conLai / dem[1 - chinh];

            ull ma[2] = {MOD, MOD};    // MOD nghĩa là chưa biết
            int viTri = 0;
            bool ok = true;

            for (int i = 0; i < n && ok; i++) {
                int c = a[i] - '0';
                ull nay = maBam(viTri, doDai[c]);

                if (ma[c] == MOD) ma[c] = nay;
                if (ma[c] != nay) ok = false;

                viTri += doDai[c];
            }

            if (ok && (doDai[0] != doDai[1] || ma[0] != ma[1])) dapAn++;
        }

        cout << dapAn << '\n';
    }

    return 0;
}
