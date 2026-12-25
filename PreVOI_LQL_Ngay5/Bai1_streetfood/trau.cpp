// Trâu O(n^4): thử mọi cặp đoạn [l1,r1], [l2,r2] rời nhau.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<string> a(n); map<string,int> id;
    for (auto &s : a) { cin >> s; id.emplace(s, id.size()); }
    long long full = (1LL << id.size()) - 1; int best = n;
    for (int l = 0; l < n; l++) { long long m = 0;
        for (int r = l; r < n; r++) { m |= 1LL << id[a[r]];
            if (m == full) best = min(best, r - l + 1);
            for (int s = r + 1; s < n; s++) { long long q = m;
                for (int e = s; e < n; e++) { q |= 1LL << id[a[e]]; if (q == full) best = min(best, r - l + 1 + e - s + 1); } } } }
    cout << best << '\n';
}
