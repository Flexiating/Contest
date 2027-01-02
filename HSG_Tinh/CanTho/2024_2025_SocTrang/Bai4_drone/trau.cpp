// Lời giải trâu: lặp nhiều lượt trên toàn kho tới khi không ô nào tốt hơn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n[3], s[3], t[3];
    for (int &x : n) cin >> x;
    for (int &x : s) cin >> x;
    for (int &x : t) cin >> x;

    map<array<int, 3>, int> d;

    for (int x = 0; x < n[0]; x++) {
        for (int y = 0; y < n[1]; y++) {
            string dong;
            cin >> dong;
            for (int z = 0; z < n[2]; z++) if (dong[z] == '0') d[{x, y, z}] = 1e9;
        }
    }

    d[{s[0], s[1], s[2]}] = 0;

    for (bool doi = true; doi;) {
        doi = false;

        for (auto &[o, xa] : d) {
            for (int i = 0; i < 3; i++) {
                for (int b : {-1, 1}) {
                    auto p = o;
                    p[i] += b;
                    auto it = d.find(p);
                    if (it != d.end() && it->second + 1 < xa) xa = it->second + 1, doi = true;
                }
            }
        }
    }

    int kq = d[{t[0], t[1], t[2]}];
    cout << (kq == 1e9 ? -1 : kq) << endl;

    return 0;
}
