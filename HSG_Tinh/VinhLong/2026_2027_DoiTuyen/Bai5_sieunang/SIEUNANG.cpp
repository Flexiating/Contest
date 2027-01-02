// Giáo sư Siêu Năng - O(A log log A + T log A)
//
// Số ước của x là số nguyên tố khi và chỉ khi x = p^(q - 1), với p và q nguyên tố.
//   - q = 2: x là số nguyên tố.
//   - q lẻ: x = p^2, p^4, p^6, p^10, ... Với x <= 10^12 thì p <= 10^6, nên liệt kê
//     được hết; có chưa tới 80 000 số như vậy.
//
// Số nguyên tố chỉ cần đếm khi b <= 10^6, dùng mảng đếm dồn. Các số với q lẻ thì
// sắp xếp rồi tìm nhị phân.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1'000'000;
const long long GIOI_HAN = 1'000'000'000'000LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<bool> laHopSo(MAX + 1, false);
    vector<int> demNguyenTo(MAX + 1, 0);
    vector<long long> uocLe;   // các số có số ước là số nguyên tố lẻ

    for (long long p = 2; p <= MAX; p++) {
        demNguyenTo[p] = demNguyenTo[p - 1];
        if (laHopSo[p]) continue;

        demNguyenTo[p]++;
        for (long long j = p * p; j <= MAX; j += p) laHopSo[j] = true;

        long long x = p;

        for (int soUoc = 3; x <= GIOI_HAN / p; soUoc++) {
            x *= p;   // x = p^(soUoc - 1), có soUoc ước

            bool nguyenTo = true;
            for (int d = 2; d * d <= soUoc; d++) {
                if (soUoc % d == 0) nguyenTo = false;
            }

            if (nguyenTo) uocLe.push_back(x);
        }
    }

    sort(uocLe.begin(), uocLe.end());

    int t;
    cin >> t;

    while (t--) {
        long long a, b;
        cin >> a >> b;

        long long dapAn = upper_bound(uocLe.begin(), uocLe.end(), b) - lower_bound(uocLe.begin(), uocLe.end(), a);

        if (b <= MAX) dapAn += demNguyenTo[b] - demNguyenTo[a - 1];

        cout << dapAn << '\n';
    }

    return 0;
}
