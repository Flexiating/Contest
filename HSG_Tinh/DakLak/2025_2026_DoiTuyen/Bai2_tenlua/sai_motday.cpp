// Sai: chỉ xét tổ hợp gồm các tên lửa mạnh nhất vừa đủ đạt P.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long P;
    cin >> n >> P;

    vector<pair<long long, int>> a(n);
    for (int i = 0; i < n; i++) cin >> a[i].first, a[i].second = i + 1;
    sort(a.rbegin(), a.rend());

    vector<int> kq;
    long long tong = 0;

    for (auto [x, i] : a) {
        if (tong >= P) break;
        tong += x;
        kq.push_back(i);
    }

    sort(kq.begin(), kq.end());
    for (int x : kq) cout << x << ' ';
    cout << endl;

    return 0;
}
