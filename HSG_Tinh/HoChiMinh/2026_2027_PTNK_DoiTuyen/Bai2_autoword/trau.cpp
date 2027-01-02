// AUTOWORD - lời giải trâu O(26^N * N * tổng độ dài).

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<string> t;
string s;
long long dem;

void thu(int i) {
    if (i == n) { dem++; return; }
    for (char c = 'a'; c <= 'z'; c++) {
        s.push_back(c);
        bool ok = true;
        for (auto &x : t) if (x.size() <= s.size() && s.compare(s.size() - x.size(), x.size(), x) == 0) ok = false;
        if (ok) thu(i + 1);
        s.pop_back();
    }
}

int main() {
    cin >> n >> m;
    t.resize(m);
    for (auto &x : t) cin >> x;
    thu(0);
    cout << dem % 1000000007 << '\n';
}
