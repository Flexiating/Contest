// Lời giải trâu: thử mọi hoán vị khác nhau của xâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int q;
    cin >> s >> q;

    vector<pair<int, int>> hoi(q);
    for (auto &[x, y] : hoi) cin >> x >> y;

    vector<long long> dapAn(q, 0);
    string t = s;
    sort(t.begin(), t.end());

    int nua = s.size() / 2;

    do {
        set<char> trai(t.begin(), t.begin() + nua), phai(t.begin() + nua, t.end());
        bool dep = true;

        for (char c : trai) dep = dep && !phai.count(c);

        if (!dep) continue;

        for (int i = 0; i < q; i++) {
            char a = s[hoi[i].first - 1], b = s[hoi[i].second - 1];
            dapAn[i] += trai.count(a) == trai.count(b);
        }
    } while (next_permutation(t.begin(), t.end()));

    for (long long x : dapAn) cout << x % 1000000007 << '\n';

    return 0;
}
