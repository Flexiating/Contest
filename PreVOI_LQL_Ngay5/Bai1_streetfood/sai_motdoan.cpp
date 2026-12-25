// SAI: chỉ xét một đoạn.
#include <bits/stdc++.h>
using namespace std;
int main() { int n; cin >> n; vector<string> a(n); set<string> S; for (auto &s : a) { cin >> s; S.insert(s); }
    map<string,int> c; int best = n, l = 0;
    for (int r = 0; r < n; r++) { c[a[r]]++; while (c.size() == S.size()) { best = min(best, r - l + 1); if (!--c[a[l]]) c.erase(a[l]); l++; } }
    cout << best << '\n'; }
