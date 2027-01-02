// Sai: lần lượt đặt tường vào chỗ cứu được nhiều quân nhất nếu chỉ tính riêng từng chỗ.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, D, T;
    cin >> n >> D >> T;

    vector<long long> t(n);
    for (auto &x : t) cin >> x;

    vector<int> cuu;
    int tong = 0, dangCuu = 0;
    long long luc = LLONG_MAX / 2;

    for (int i = 0; i < n; i++) {
        luc = min(t[i], luc + 1);

        if (luc <= T) tong++;

        if (t[i] <= T) {
            if (dangCuu) cuu.push_back(dangCuu);
            dangCuu = 0;
        } else if (luc <= T) {
            dangCuu++;
        }
    }

    if (dangCuu) cuu.push_back(dangCuu);
    sort(cuu.rbegin(), cuu.rend());

    for (int i = 0; i < D && i < (int)cuu.size(); i++) tong -= cuu[i];

    cout << tong << endl;

    return 0;
}
