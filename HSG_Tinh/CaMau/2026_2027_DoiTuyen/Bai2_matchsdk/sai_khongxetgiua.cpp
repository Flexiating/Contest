// SAI: chỉ xét chỗ khác đầu tiên và cuối cùng, không xét phần giữa.

#include <bits/stdc++.h>
using namespace std;

vector<int> z(const string &s) {
    int n = s.size();
    vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}

int main() {
    string t, p;
    int k;
    cin >> t >> p >> k;
    int n = t.size(), m = p.size();
    vector<int> a = z(p + "#" + t), kq;
    reverse(t.begin(), t.end()), reverse(p.begin(), p.end());
    vector<int> b = z(p + "#" + t);
    for (int s = 0; s + m <= n; s++) if (a[m + 1 + s] < m && m - 1 - b[n - s + 1] - a[m + 1 + s] == k) kq.push_back(s + 1);
    cout << kq.size() << '\n';
    for (int x : kq) cout << x << ' ';
    cout << '\n';
}
