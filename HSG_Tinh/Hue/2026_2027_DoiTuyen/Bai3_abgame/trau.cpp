// Lời giải trâu: thử mọi dãy b.

#include <bits/stdc++.h>
using namespace std;

int n, totNhat = INT_MAX;
vector<int> a;

void thu(int i, int con) {
    if (i == n - 1) {
        a[i] -= con;

        int lonNhat = INT_MIN;

        for (int l = 0; l < n; l++) {
            int tong = 0;

            for (int r = l; r < n; r++) {
                tong += a[r];
                lonNhat = max(lonNhat, tong);
            }
        }

        totNhat = min(totNhat, lonNhat);
        a[i] += con;
        return;
    }

    for (int b = 0; b <= con; b++) {
        a[i] -= b;
        thu(i + 1, con - b);
        a[i] += b;
    }
}

int main() {
    int k;
    cin >> n >> k;

    a.resize(n);
    for (int &x : a) cin >> x;

    thu(0, k);
    cout << totNhat << endl;

    return 0;
}
