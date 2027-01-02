// Tổ kiến - đếm theo số bước chéo, O(n + m)
//
// Nếu đi k bước chéo thì còn n - k bước ngang và m - k bước dọc. Số cách xếp thứ tự các bước
// là (n + m - k)! / (k! (n - k)! (m - k)!), và mỗi cách xếp có a^(n-k) * b^(m-k) * c^k cách
// chọn cạnh. Cộng theo mọi k từ 0 tới min(n, m).

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long luyThua(long long x, long long mu) {
    long long kq = 1;

    for (x %= MOD; mu > 0; mu /= 2) {
        if (mu % 2 == 1) kq = kq * x % MOD;
        x = x * x % MOD;
    }

    return kq;
}

vector<int> bangLuyThua(long long x, int n) {
    vector<int> bang(n + 1, 1);
    for (int i = 1; i <= n; i++) bang[i] = bang[i - 1] * x % MOD;

    return bang;
}

int main() {
    int n, m;
    long long a, b, c;
    cin >> n >> m >> a >> b >> c;

    vector<int> giaiThua(n + m + 1, 1);
    for (int i = 1; i <= n + m; i++) giaiThua[i] = 1LL * giaiThua[i - 1] * i % MOD;

    int lon = max(n, m), nho = min(n, m);

    vector<int> nghichDao(lon + 1);    // nghịch đảo của i!
    nghichDao[lon] = luyThua(giaiThua[lon], MOD - 2);
    for (int i = lon; i > 0; i--) nghichDao[i - 1] = 1LL * nghichDao[i] * i % MOD;

    vector<int> muA = bangLuyThua(a, n), muB = bangLuyThua(b, m), muC = bangLuyThua(c, nho);

    long long dapAn = 0;

    for (int k = 0; k <= nho; k++) {
        long long cach = 1LL * giaiThua[n + m - k] * nghichDao[k] % MOD;
        cach = cach * nghichDao[n - k] % MOD * nghichDao[m - k] % MOD;
        cach = cach * muA[n - k] % MOD * muB[m - k] % MOD * muC[k] % MOD;

        dapAn += cach;
    }

    cout << dapAn % MOD << endl;

    return 0;
}
