// Sai: chỉ giữ lại một dãy con tăng dài nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> c;
    for (int i = 0, x; i < n; i++) {
        cin >> x;
        auto p = lower_bound(c.begin(), c.end(), x);
        if (p == c.end()) c.push_back(x);
        else *p = x;
    }
    cout << n - c.size() << '\n';
    return 0;
}
