// SAI: bắt Sóc phải dừng ở bậc cuối cùng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> f(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;
        f[i] = a + *max_element(f.begin() + max(0, i - k), f.begin() + i);
    }

    cout << f[n] << endl;

    return 0;
}
