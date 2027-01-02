// Lời giải trâu: với mỗi trạm, thử bỏ qua, mở đoạn mới hoặc nối tiếp đoạn đang có.

#include <bits/stdc++.h>
using namespace std;

int n, K;
vector<array<long long, 3>> a;
long long totNhat = 0;

// dau: trạm đầu của đoạn đang mở, -1 nếu không có.
void thu(int i, int soDoan, int dau, long long da, long long diem) {
    bool dongDuoc = (dau == -1 || da >= a[i - 1][0] - a[dau][0]);

    if (dongDuoc) totNhat = max(totNhat, diem);
    if (i == n) return;

    if (dongDuoc) {
        thu(i + 1, soDoan, -1, 0, diem);
        if (soDoan < K) thu(i + 1, soDoan + 1, i, a[i][2], diem + a[i][1]);
    }

    if (dau != -1) thu(i + 1, soDoan, dau, da + a[i][2], diem + a[i][1]);
}

int main() {
    cin >> n >> K;

    if (n > 20) return 1;

    a.resize(n);
    for (auto &[x, g, r] : a) cin >> x >> g >> r;
    sort(a.begin(), a.end());

    thu(0, 0, -1, 0, 0);

    cout << totNhat << endl;

    return 0;
}
