// SAI: đếm riêng cho từng loại nguyên liệu rồi lấy số nhỏ hơn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 1'000'000'007;

    int m, A, B;
    cin >> m >> A >> B;

    if (max(A, B) > 2'000'000) return 1;

    vector<int> f(A + 1, 0), g(B + 1, 0);
    f[0] = g[0] = 1;

    while (m--) {
        int a, b;
        cin >> a >> b;

        for (int i = a; i <= A; i++) f[i] = (f[i] + f[i - a]) % MOD;
        for (int i = b; i <= B; i++) g[i] = (g[i] + g[i - b]) % MOD;
    }

    cout << min(f[A], g[B]) << endl;

    return 0;
}
