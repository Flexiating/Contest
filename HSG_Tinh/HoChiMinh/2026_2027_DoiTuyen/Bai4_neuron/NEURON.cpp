// Mạng nơ-ron - O(L * 2^20 * 20)
//
// Trạng thái của một tầng là một dãy bit. Gọi itNhat[mask] là số nơ-ron tầng
// 1 ít nhất phải bật để tầng đang xét có trạng thái mask. Từ mỗi mask tới
// được, trạng thái tầng sau là xác định duy nhất, nên cứ đẩy từng tầng một.
//
// Tính T(v) cho mọi mask: bỏ bit thấp nhất u của mask thì được một mask nhỏ hơn
// đã có kết quả, nên T[mask] = T[mask bỏ bit u] + trọng số (u, v).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int l, k;
    cin >> l >> k;

    vector<int> n(l);
    for (int &x : n) cin >> x;

    const int VO_CUNG = 99;
    vector<int> itNhat(1 << n[0]);

    for (int mask = 0; mask < (1 << n[0]); mask++) {
        itNhat[mask] = __builtin_popcount(mask);
    }

    for (int tang = 0; tang + 1 < l; tang++) {
        int soMask = 1 << n[tang];
        vector<vector<int>> trongSo(n[tang], vector<int>(n[tang + 1]));

        for (auto &hang : trongSo) {
            for (int &x : hang) cin >> x;
        }

        vector<int> sangTiep(soMask, 0);
        vector<signed char> t(soMask, 0);

        for (int v = 0; v < n[tang + 1]; v++) {
            for (int mask = 1; mask < soMask; mask++) {
                int u = __builtin_ctz(mask);

                t[mask] = t[mask & (mask - 1)] + trongSo[u][v];

                if (t[mask] >= 1) sangTiep[mask] |= 1 << v;
            }
        }

        vector<int> tiep(1 << n[tang + 1], VO_CUNG);

        for (int mask = 0; mask < soMask; mask++) {
            int sau = sangTiep[mask];

            tiep[sau] = min(tiep[sau], itNhat[mask]);
        }

        itNhat = tiep;
    }

    int dapAn = VO_CUNG;

    for (int mask = 0; mask < (1 << n[l - 1]); mask++) {
        if (__builtin_popcount(mask) >= k) dapAn = min(dapAn, itNhat[mask]);
    }

    cout << (dapAn == VO_CUNG ? -1 : dapAn) << '\n';

    return 0;
}
