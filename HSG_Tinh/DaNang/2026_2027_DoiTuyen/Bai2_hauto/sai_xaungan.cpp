// Sai: xâu ngắn hơn k vẫn được tính, lấy cả xâu làm hậu tố.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<string> s(n);
    for (string &x : s) cin >> x;

    while (q--) {
        string p;
        size_t k;
        cin >> p >> k;

        set<string> hauTo;

        for (const string &x : s)
            if (x.compare(0, p.size(), p) == 0) hauTo.insert(x.size() < k ? x : x.substr(x.size() - k));

        cout << hauTo.size() << '\n';
    }

    return 0;
}
