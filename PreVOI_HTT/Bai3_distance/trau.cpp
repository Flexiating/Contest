// DISTANCE - trau O(T * N^2): thu moi cap diem theo dung dinh nghia (test nho).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, q; cin >> n; vector<ll> x(n), y(n); for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
    cin >> q;
    while (q--) {
        char c; cin >> c;
        if (c == 'U') { int i; cin >> i; cin >> x[i] >> y[i]; }
        else { int l, r; cin >> l >> r; ll b = 0; for (int i = l; i <= r; i++) for (int j = i + 1; j <= r; j++) b = max(b, llabs(x[i] - x[j]) + llabs(y[i] - y[j])); cout << b << "\n"; }
    }
}
