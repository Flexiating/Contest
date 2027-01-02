// Lời giải trâu: mỗi viên cho người thứ nhất, người thứ hai hoặc bỏ, O(3^n).

#include <bits/stdc++.h>
using namespace std;

int n, w[505], v[505];
int dapAn = 0;

void thu(int i, int lech, int lonA, int lonB) {
    if (i == n) {
        if (lech == 0 && lonA > 0) dapAn = max(dapAn, abs(lonA - lonB));
        return;
    }

    thu(i + 1, lech, lonA, lonB);
    thu(i + 1, lech + w[i], max(lonA, v[i]), lonB);
    thu(i + 1, lech - w[i], lonA, max(lonB, v[i]));
}

int main() {
    cin >> n;
    for (int i = 0; i < n; i++) cin >> w[i];
    for (int i = 0; i < n; i++) cin >> v[i];

    thu(0, 0, 0, 0);
    cout << dapAn << endl;

    return 0;
}
