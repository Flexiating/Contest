// Sai: lần lượt chọn viên tốt nhất cho từng nhẫn, còn lại mới làm dây chuyền.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, X, Y;
    cin >> n >> X >> Y;

    vector<long long> b(n);
    for (auto &x : b) cin >> x;
    vector<vector<long long>> a(n, vector<long long>(X));
    for (auto &h : a) for (auto &x : h) cin >> x;

    vector<bool> dung(n, false);
    long long tong = 0;

    for (int j = 0; j < X; j++) {
        int t = -1;
        for (int i = 0; i < n; i++) if (!dung[i] && (t < 0 || a[i][j] > a[t][j])) t = i;
        dung[t] = true;
        tong += a[t][j];
    }

    vector<long long> con;
    for (int i = 0; i < n; i++) if (!dung[i]) con.push_back(b[i]);
    sort(con.rbegin(), con.rend());
    for (int i = 0; i < Y; i++) tong += con[i];

    cout << tong << endl;

    return 0;
}
