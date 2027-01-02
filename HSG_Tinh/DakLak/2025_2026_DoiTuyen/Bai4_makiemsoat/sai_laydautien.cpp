// Sai: chọn đúng đoạn nhưng in lần xuất hiện đầu tiên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    map<int, vector<int>> viTri;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        viTri[a[i]].push_back(i);
    }

    size_t f = 0;
    for (auto &[x, v] : viTri) f = max(f, v.size());

    array<int, 3> tot = {0, 0, 0};

    for (auto &[x, v] : viTri) {
        if (v.size() != f) continue;
        int d = 1;

        while (v.back() + d < n) {
            bool ok = true;
            for (int p : v) if (a[p + d] != a[v[0] + d]) { ok = false; break; }
            if (!ok) break;
            d++;
        }

        tot = max(tot, {d, v.back(), v[0]});
    }

    cout << tot[2] + 1 << ' ' << tot[2] + tot[0] << endl;

    return 0;
}
