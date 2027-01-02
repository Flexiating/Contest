// Sai: mỗi lần cắt thêm ở chỗ làm tổng chi phí giảm nhiều nhất, giữ nguyên các chỗ đã cắt.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    // Với một đoạn, tìm chỗ cắt tốt nhất.
    auto xet = [&](int l, int r) {
        vector<int> c(n + 1), d(n + 1);
        vector<long long> p(r - l + 1), s(r - l + 1);
        for (int i = l; i < r; i++) p[i - l + 1] = p[i - l] + c[a[i]]++;
        for (int i = r - 1; i >= l; i--) s[i - l] = s[i - l + 1] + d[a[i]]++;
        array<long long, 4> tot = {-1, l, r, l};
        for (int i = 1; i < r - l; i++) tot = max(tot, {p[r - l] - p[i] - s[i], l, r, l + i});
        return pair(tot, p[r - l]);
    };
    auto [t, tong] = xet(0, n);
    priority_queue<array<long long, 4>> h;
    h.push(t);
    while (--k && !h.empty() && h.top()[0] >= 0) {
        auto [giam, l, r, m] = h.top();
        h.pop();
        tong -= giam;
        h.push(xet(l, m).first), h.push(xet(m, r).first);
    }
    cout << tong << '\n';
    return 0;
}
