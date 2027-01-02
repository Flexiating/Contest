// SAI: luôn lấy trọng tâm làm tâm đối xứng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, a = 0, b = 0, t = 0;
    cin >> n;
    vector<pair<long long, long long>> p(n);
    set<pair<long long, long long>> s;
    for (auto &[x, y] : p) cin >> x >> y, a += 2 * x, b += 2 * y, s.insert({x * n, y * n});
    for (auto [x, y] : p) t += !s.count({a - x * n, b - y * n});
    cout << t << '\n';
}
