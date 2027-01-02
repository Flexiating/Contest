// Xếp thẻ - lời giải trâu O(N!): thử mọi thứ tự.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    if (n > 9) return 1;

    vector<string> a(n);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());

    string tot;

    do {
        string s;
        for (auto &x : a) s += x;
        tot = max(tot, s);
    } while (next_permutation(a.begin(), a.end()));

    cout << tot << '\n';
}
