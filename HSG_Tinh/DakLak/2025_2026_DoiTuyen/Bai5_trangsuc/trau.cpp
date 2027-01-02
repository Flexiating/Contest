// Trâu: mỗi viên đá để lại, đưa vào dây chuyền hoặc gắn vào một chiếc nhẫn.

#include <bits/stdc++.h>
using namespace std;

int n, X, Y;
long long dapAn = -1;
vector<long long> b;
vector<vector<long long>> a;
vector<bool> dung;

void thu(int i, int soNhan, int soDay, long long tong) {
    if (i == n) {
        if (soNhan == X && soDay == Y) dapAn = max(dapAn, tong);
        return;
    }

    thu(i + 1, soNhan, soDay, tong);
    if (soDay < Y) thu(i + 1, soNhan, soDay + 1, tong + b[i]);

    for (int j = 0; j < X; j++) {
        if (dung[j]) continue;

        dung[j] = true;
        thu(i + 1, soNhan + 1, soDay, tong + a[i][j]);
        dung[j] = false;
    }
}

int main() {
    cin >> n >> X >> Y;

    b.resize(n);
    for (auto &x : b) cin >> x;
    a.assign(n, vector<long long>(X));
    for (auto &h : a) for (auto &x : h) cin >> x;
    dung.assign(X, false);

    thu(0, 0, 0, 0);

    cout << dapAn << endl;

    return 0;
}
