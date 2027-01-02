// Trâu: thử mọi cách chia các cuốn sách vào các ngăn.

#include <bits/stdc++.h>
using namespace std;

int n, dapAn;
vector<int> a, b;
vector<vector<int>> ngan;

void thu(int i) {
    if ((int)ngan.size() >= dapAn) return;

    if (i == n) {
        dapAn = ngan.size();
        return;
    }

    for (size_t g = 0; g < ngan.size(); g++) {
        bool ok = true;

        for (int j : ngan[g]) {
            if ((a[i] < a[j]) == (b[i] < b[j])) ok = false;
        }

        if (ok) {
            ngan[g].push_back(i);
            thu(i + 1);
            ngan[g].pop_back();
        }
    }

    ngan.push_back({i});
    thu(i + 1);
    ngan.pop_back();
}

int main() {
    int T;
    cin >> T;

    while (T--) {
        cin >> n;

        a.assign(n, 0);
        b.assign(n, 0);
        for (int &x : a) cin >> x;
        for (int &x : b) cin >> x;

        dapAn = n + 1;
        ngan.clear();
        thu(0);

        cout << dapAn << '\n';
    }

    return 0;
}
