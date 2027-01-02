// Sai: chỉ tính các số là tích của hai số nguyên tố khác nhau, quên các số p^3.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    vector<pair<int, int>> hoi(q);
    int nho = INT_MAX, lon = 0;

    for (auto &[a, b] : hoi) {
        cin >> a >> b;
        nho = min(nho, a);
        lon = max(lon, b);
    }

    vector<int> cong(lon - nho + 2, 0), conLai(lon - nho + 1), thuaSo(lon - nho + 1, 0);
    vector<bool> chinhPhuong(lon - nho + 1, false);
    iota(conLai.begin(), conLai.end(), nho);

    for (int p = 2; 1LL * p * p <= lon; p++) {
        bool nguyenTo = true;
        for (int d = 2; d * d <= p; d++) nguyenTo = nguyenTo && p % d != 0;

        if (!nguyenTo) continue;

        for (long long x = (nho + p - 1LL) / p * p; x <= lon; x += p) {
            int i = x - nho;
            conLai[i] /= p;
            thuaSo[i]++;
            if (conLai[i] % p == 0) chinhPhuong[i] = true;
        }
    }

    for (int i = 0; i <= lon - nho; i++) {
        thuaSo[i] += conLai[i] > 1;
        cong[i + 1] = cong[i] + (thuaSo[i] == 2 && !chinhPhuong[i]);
    }

    for (auto [a, b] : hoi) cout << cong[b - nho + 1] - cong[a - nho] << '\n';

    return 0;
}
