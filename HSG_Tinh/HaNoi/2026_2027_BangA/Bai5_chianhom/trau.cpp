// Chia nhóm - lời giải trâu O(2^N * N): thử mọi cách đặt vách ngăn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    int dapAn = 1;

    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
        map<int, set<int>> nhomCua;
        int nhom = 0;

        for (int i = 0; i < n; i++) {
            nhomCua[a[i]].insert(nhom);

            if (mask >> i & 1) nhom++;
        }

        bool dung = true;

        for (auto &[giaTri, tap] : nhomCua) {
            if (tap.size() > 2) dung = false;
        }

        if (dung) dapAn = max(dapAn, nhom + 1);
    }

    cout << dapAn << '\n';

    return 0;
}
