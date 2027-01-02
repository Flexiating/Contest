// SAI: khởi tạo đáp án bằng 0 nên sai khi mọi cách chia đều lỗ.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    long long c;
    cin >> n >> c >> k;
    vector<long long> s(n + 1), f(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> s[i], s[i] += s[i - 1];
        for (int j = max(0, i - k); j < i; j++) f[i] = max(f[i], f[j] + (s[i] - s[j]) * (s[i] - s[j]) - c);
    }
    cout << f[n] << '\n';
}
