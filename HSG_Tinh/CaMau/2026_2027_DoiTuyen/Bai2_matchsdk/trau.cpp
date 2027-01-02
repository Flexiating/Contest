// Tìm kiếm xâu - lời giải trâu O(|T| * |P|).

#include <bits/stdc++.h>
using namespace std;

int main() {
    string t, p;
    int k;
    cin >> t >> p >> k;

    vector<int> kq;

    for (size_t s = 0; s + p.size() <= t.size(); s++) {
        int dem = 0, dau = 0, cuoi = 0;

        for (size_t i = 0; i < p.size(); i++)
            if (t[s + i] != p[i]) { if (!dem++) dau = i; cuoi = i; }

        if (dem == 2 && cuoi - dau == k) kq.push_back(s + 1);
    }

    cout << kq.size() << '\n';
    for (int x : kq) cout << x << ' ';
    cout << '\n';
}
