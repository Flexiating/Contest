// Hội thảo - lời giải trâu O(N^2 log N): ở mỗi khoảng thời gian, sắp xếp lại người có mặt.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<array<long long, 4>> p(n);
    vector<long long> t;

    for (auto &[a, b, s, f] : p) {
        cin >> a >> b >> s >> f;
        t.push_back(s);
        t.push_back(f);
    }

    sort(t.begin(), t.end());

    __int128 kq = 0;

    for (size_t i = 1; i < t.size(); i++) {
        if (t[i] == t[i - 1]) continue;

        vector<long long> c;
        __int128 tong = 0;

        for (auto [a, b, s, f] : p) {
            if (s <= t[i - 1] && t[i] <= f) {
                tong += b;
                c.push_back(a - b);
            }
        }

        sort(c.rbegin(), c.rend());
        for (int j = 0; j < m && j < (int) c.size() && c[j] > 0; j++) tong += c[j];

        kq += tong * (t[i] - t[i - 1]);
    }

    cout << (long long) kq << '\n';
}
