// SAI: sắp giảm dần theo từ điển, nên "20" đứng trước "2".

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<string> a(n);
    for (auto &x : a) cin >> x;
    sort(a.rbegin(), a.rend());
    for (auto &x : a) cout << x;
    cout << '\n';
}
