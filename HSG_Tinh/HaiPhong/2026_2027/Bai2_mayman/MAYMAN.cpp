// Số may mắn - sàng trên đoạn, O(D log log D + Q) với D = max B - min A
//
// Mọi truy vấn nằm trong một đoạn dài không quá 10^6 + 1 số. Dùng các số nguyên tố tới
// sqrt(max B) để phân tích mọi số trong đoạn, từ đó đếm được số ước của từng số. Sau đó
// dùng tổng cộng dồn để trả lời truy vấn.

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

    int dai = lon - nho + 1;
    vector<int> conLai(dai), soUoc(dai, 1);
    iota(conLai.begin(), conLai.end(), nho);

    int can = sqrt((double)lon) + 1;
    vector<bool> hopSo(can + 1, false);

    for (int p = 2; p <= can; p++) {
        if (hopSo[p]) continue;

        for (long long x = 1LL * p * p; x <= can; x += p) hopSo[x] = true;

        // Bội đầu tiên của p không nhỏ hơn nho.
        for (long long x = (nho + p - 1LL) / p * p; x <= lon; x += p) {
            int i = x - nho, mu = 0;

            while (conLai[i] % p == 0) {
                conLai[i] /= p;
                mu++;
            }

            soUoc[i] *= mu + 1;
        }
    }

    vector<int> cong(dai + 1, 0);

    for (int i = 0; i < dai; i++) {
        if (conLai[i] > 1) soUoc[i] *= 2;    // còn lại một thừa số nguyên tố lớn
        cong[i + 1] = cong[i] + (soUoc[i] == 4);
    }

    for (auto [a, b] : hoi) cout << cong[b - nho + 1] - cong[a - nho] << '\n';

    return 0;
}
