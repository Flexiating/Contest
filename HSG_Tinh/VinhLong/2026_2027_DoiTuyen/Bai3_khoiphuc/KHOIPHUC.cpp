// Khôi phục tín hiệu - O(A log log A + T * log^2 A)
//
// Phân tích a = tích p^e. Cần n! chia hết cho p^(e * k) với mỗi p, và n là số lớn
// nhất trong các số ít nhất tìm được cho từng p.
//
// Với một số nguyên tố p và số mũ cần có m: (p^j)! chứa p với số mũ
//     V_j = 1 + p + ... + p^(j - 1).
// Đi từ j lớn xuống nhỏ, lấy m / V_j lần khối p^j. Tổng các khối chính là n nhỏ
// nhất có số mũ không dưới m.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1'000'000;

long long nhoNhat(long long p, long long m) {
    vector<pair<long long, long long>> khoi = {{p, 1}};   // (p^j, V_j)

    while (khoi.back().second * p + 1 <= m) {
        auto [luyThua, v] = khoi.back();
        khoi.push_back({luyThua * p, v * p + 1});
    }

    long long n = 0;

    for (int j = khoi.size() - 1; j >= 0 && m > 0; j--) {
        auto [luyThua, v] = khoi[j];

        n += m / v * luyThua;
        m %= v;
    }

    return n;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> uocNguyenTo(MAX + 1, 0);

    for (int i = 2; i <= MAX; i++) {
        if (uocNguyenTo[i] != 0) continue;

        for (int j = i; j <= MAX; j += i) {
            if (uocNguyenTo[j] == 0) uocNguyenTo[j] = i;
        }
    }

    int t;
    cin >> t;

    while (t--) {
        int a, k;
        cin >> a >> k;

        long long dapAn = 0;

        while (a > 1) {
            int p = uocNguyenTo[a], e = 0;

            while (a % p == 0) {
                a /= p;
                e++;
            }

            dapAn = max(dapAn, nhoNhat(p, (long long) e * k));
        }

        cout << dapAn << '\n';
    }

    return 0;
}
