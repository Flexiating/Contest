// Lời giải trâu: thử mọi cách nâng núi, đổ từng đơn vị nước.

#include <bits/stdc++.h>
using namespace std;

int n, q, k;
vector<int> h;
int totNhat;

int demNgap(int w) {
    vector<int> cao = h;
    int xa = 0;

    while (w--) {
        int i = 0;
        while (i < n && i + 1 <= n - 1 && cao[i + 1] <= cao[i]) i++;

        xa = max(xa, i);

        if (i < n - 1)
            cao[i]++;    // nước dừng lại ở đây
        // Ở núi cuối, nước chảy ra ngoài.
    }

    return xa + 1;
}

void thu(int i, int con, int w) {
    if (i == n) {
        totNhat = min(totNhat, demNgap(w));
        return;
    }

    for (int them = 0; them <= con; them++) {
        h[i] += them;
        thu(i + 1, con - them, w);
        h[i] -= them;
    }
}

int main() {
    cin >> n;

    h.resize(n);
    for (int &x : h) cin >> x;

    cin >> q >> k;

    for (int i = 0; i < q; i++) {
        int w;
        cin >> w;

        totNhat = n;
        thu(0, k, w);
        cout << totNhat << " \n"[i == q - 1];
    }

    return 0;
}
