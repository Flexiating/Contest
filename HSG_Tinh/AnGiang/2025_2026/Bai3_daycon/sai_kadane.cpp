// SAI: cửa sổ không bỏ vị trí cũ, nên đoạn có thể dài hơn V.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, u, v;
    cin >> n >> u >> v;
    vector<long long> s(n + 1);
    for (int i = 1; i <= n; i++) cin >> s[i], s[i] += s[i - 1];
    long long nho = 4e18, kq = -4e18;
    for (int i = u; i <= n; i++) nho = min(nho, s[i - u]), kq = max(kq, s[i] - nho);
    cout << kq << '\n';
}
