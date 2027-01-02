// SAI: các dãy con giống nhau về nội dung chỉ tính một lần.

#include <bits/stdc++.h>
using namespace std;

long long n, k, b, m;
vector<int> a;
void thu(int i, long long h) {
    map<int, int> dau;
    for (int j = i; j < n; j++) dau.insert({a[j], j});
    for (auto [v, j] : dau) { if (k-- <= 0) return; long long g = (h * b + v) % m; cout << g << '\n'; thu(j + 1, g); if (k <= 0) return; }
}
int main() { cin >> n >> k >> b >> m; a.resize(n); for (int &x : a) cin >> x; thu(0, 0); }
