// Trâu: với mỗi trò, thử chơi hoặc chỉ xem giới thiệu.

#include <bits/stdc++.h>
using namespace std;

int n;
long long a, b, dapAn = 0;
vector<long long> k;

void thu(int i, long long conLai, long long tong) {
    dapAn = max(dapAn, tong);
    if (i == n) return;

    if (conLai >= a) thu(i + 1, conLai - a, tong + k[i]);
    if (conLai >= b) thu(i + 1, conLai - b, tong);
}

int main() {
    long long t;
    cin >> n >> t >> a >> b;

    k.resize(n);
    for (auto &x : k) cin >> x;

    thu(0, t, 0);

    cout << dapAn << endl;

    return 0;
}
