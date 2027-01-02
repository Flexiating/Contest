// Đếm đường đi - tổ hợp, O(N + M)
//
// Một đường đi gồm k bước chéo, N - k bước ngang và M - k bước dọc. Số cách xếp thứ tự các bước là
//   (N + M - k)! / ((N - k)! (M - k)! k!),
// mỗi bước ngang, dọc, chéo lại có A, B, C cách chọn đường. Đáp án là tổng theo k của
//   số cách xếp * A^(N-k) * B^(M-k) * C^k.
//
// Giai thừa tính tới N + M, nghịch đảo giai thừa chỉ cần tính tới max(N, M).

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long luyThua(long long a, long long b) {
    long long ketQua = 1;
    a %= MOD;

    while (b > 0) {
        if (b & 1) ketQua = ketQua * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }

    return ketQua;
}

int main() {
    int n, m;
    long long A, B, C;
    cin >> n >> m >> A >> B >> C;

    int lon = max(n, m);
    int nho = min(n, m);

    vector<int> giaiThua(n + m + 1);
    giaiThua[0] = 1;
    for (int i = 1; i <= n + m; i++) giaiThua[i] = (long long)giaiThua[i - 1] * i % MOD;

    vector<int> nghichDao(lon + 1);
    nghichDao[lon] = luyThua(giaiThua[lon], MOD - 2);
    for (int i = lon; i >= 1; i--) nghichDao[i - 1] = (long long)nghichDao[i] * i % MOD;

    vector<int> muC(nho + 1);
    muC[0] = 1;
    for (int k = 1; k <= nho; k++) muC[k] = muC[k - 1] * C % MOD;

    // Duyệt k giảm dần để số mũ của A và B tăng dần từng đơn vị
    long long muAB = luyThua(A, n - nho) * luyThua(B, m - nho) % MOD;
    long long tichAB = A * B % MOD;
    long long dapAn = 0;

    for (int k = nho; k >= 0; k--) {
        long long cach = (long long)giaiThua[n + m - k] * nghichDao[k] % MOD;
        cach = cach * nghichDao[n - k] % MOD * nghichDao[m - k] % MOD;

        dapAn = (dapAn + cach * muAB % MOD * muC[k]) % MOD;
        muAB = muAB * tichAB % MOD;
    }

    cout << dapAn << endl;

    return 0;
}
