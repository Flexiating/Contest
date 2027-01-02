// SAI: luôn cưa thanh đang có mảnh dài nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> a(n), c(n, 1);
    priority_queue<pair<long long, int>> q;
    multiset<long long> s;
    for (int i = 0; i < n; i++) cin >> a[i], q.push({a[i], i}), s.insert(a[i]);
    while (m--) {
        int i = q.top().second;
        q.pop(), s.erase(s.find(a[i] / c[i])), c[i]++, s.insert(a[i] / c[i]), q.push({(a[i] + c[i] - 1) / c[i], i});
        cout << q.top().first - *s.begin() << ' ';
    }
    cout << '\n';
}
