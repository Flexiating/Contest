// SAI: với mỗi vị trí chỉ giữ cách chia có nhiều đoạn nhất rồi có đoạn cuối nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; i++) cin >> p[i], p[i] += p[i - 1];
    vector<pair<int, int>> f(n + 1, {-1, 0});
    f[0] = {0, 0};
    for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) { int s = p[i] - p[j]; if (f[j].first >= 0 && s > 0 && s >= -f[j].second) f[i] = max(f[i], {f[j].first + 1, -s}); }
    cout << f[n].first << '\n';
}
