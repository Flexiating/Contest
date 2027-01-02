// Sai: mỗi lượt lấy một dãy con tăng dài nhất thay vì quét tham lam.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    for (int luot = 0; !a.empty() && luot < 50; luot++) {
        int m = a.size(), cuoi = -1;
        vector<int> d, vt, tr(m);
        for (int i = 0; i < m; i++) {
            int p = lower_bound(d.begin(), d.end(), a[i]) - d.begin();
            if (p == (int)d.size()) d.push_back(0), vt.push_back(0);
            d[p] = a[i], vt[p] = i, tr[i] = p ? vt[p - 1] : -1;
        }
        vector<bool> lay(m);
        for (cuoi = vt.back(); cuoi >= 0; cuoi = tr[cuoi]) lay[cuoi] = true;
        vector<int> b;
        for (int i = 0; i < m; i++) if (lay[i]) cout << a[i] << ' ';
        else b.push_back(a[i]);
        cout << '\n';
        a = b;
    }
    return 0;
}
