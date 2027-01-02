// Sai: lấy dãy tăng dài nhất rồi mới tính trọng số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> v(n), w(n), d;
    vector<long long> s;
    for (int &x : v) cin >> x;
    for (int &x : w) cin >> x;
    for (int i = 0; i < n; i++) {
        int p = lower_bound(d.begin(), d.end(), v[i]) - d.begin();
        long long t = (p ? s[p - 1] : 0) + w[i];
        if (p == (int)d.size()) d.push_back(v[i]), s.push_back(t);
        else d[p] = v[i], s[p] = t;
    }
    cout << s.back() << '\n';
    return 0;
}
