// Lời giải trâu: thử mọi thứ tự lấy hàng và mọi cách ngắt chuyến.

#include <bits/stdc++.h>
using namespace std;

int k, totNhat = INT_MAX;
vector<vector<int>> d;
vector<bool> daLay;

// dang: vị trí hiện tại (k là trạm S); cam: số món đang mang.
void thu(int dang, int cam, int soLay, int tong) {
    if (soLay == k) {
        totNhat = min(totNhat, tong + d[dang][k]);
        return;
    }

    if (cam > 0) thu(k, 0, soLay, tong + d[dang][k]);
    if (cam == 2) return;

    for (int i = 0; i < k; i++) {
        if (daLay[i]) continue;

        daLay[i] = true;
        thu(i, cam + 1, soLay + 1, tong + d[dang][i]);
        daLay[i] = false;
    }
}

int main() {
    int n, m;
    cin >> n >> m >> k;

    vector<string> a(n);
    for (string &s : a) cin >> s;

    vector<int> o;
    int s = 0;

    for (int i = 0; i < n * m; i++) {
        if (a[i / m][i % m] == 'X') o.push_back(i);
        if (a[i / m][i % m] == 'S') s = i;
    }

    o.push_back(s);

    const int XA = 1000000;
    d.assign(k + 1, vector<int>(k + 1));

    for (int goc = 0; goc <= k; goc++) {
        vector<int> xa(n * m, XA);
        xa[o[goc]] = 0;

        bool doi = true;

        while (doi) {
            doi = false;

            for (int i = 0; i < n * m; i++) {
                if (a[i / m][i % m] == '#') continue;

                int x = xa[i];
                if (i >= m) x = min(x, xa[i - m] + 1);
                if (i + m < n * m) x = min(x, xa[i + m] + 1);
                if (i % m) x = min(x, xa[i - 1] + 1);
                if (i % m < m - 1) x = min(x, xa[i + 1] + 1);

                if (x < xa[i]) {
                    xa[i] = x;
                    doi = true;
                }
            }
        }

        for (int i = 0; i <= k; i++) d[goc][i] = xa[o[i]];
    }

    for (int i = 0; i < k; i++) {
        if (d[k][i] >= XA) {
            cout << -1 << endl;
            return 0;
        }
    }

    daLay.assign(k, false);
    thu(k, 0, 0, 0);
    cout << totNhat << endl;

    return 0;
}
