// Sai: giữ cả các số bằng số vừa giữ.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<vector<int>> l;
    while (n--) {
        int x;
        cin >> x;
        int a = 0, b = l.size();
        while (a < b) {
            int m = (a + b) / 2;
            if (l[m].back() <= x) b = m;
            else a = m + 1;
        }
        if (a == (int)l.size()) l.push_back({});
        l[a].push_back(x);
    }
    for (auto &v : l) {
        for (int x : v) cout << x << ' ';
        cout << '\n';
    }
    return 0;
}
