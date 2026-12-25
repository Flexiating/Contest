// SAI: với mỗi l, đoạn thứ nhất chỉ kéo dài khi mỗi quầy đều là loại mới, rồi tìm đoạn thứ hai ngắn nhất.
#include <bits/stdc++.h>
using namespace std;
int main() { int n; cin >> n; vector<int> a(n); map<string,int> id; for (int &v : a) { string s; cin >> s; v = id.emplace(s, (int)id.size()).first->second; }
    int k = id.size(), best = n;
    for (int l = 0; l < n; l++) { vector<char> h(k, 0); int miss = k;
        for (int r = l; r < n && !h[a[r]]; r++) { h[a[r]] = 1; miss--; if (!miss) { best = min(best, r - l + 1); break; }
            vector<int> c(k, 0); int g = 0, s = r + 1;
            for (int e = r + 1; e < n; e++) { if (!h[a[e]] && c[a[e]]++ == 0) g++; while (g == miss) { best = min(best, r - l + 1 + e - s + 1); if (!h[a[s]] && --c[a[s]] == 0) g--; s++; } } } }
    cout << best << '\n'; }
