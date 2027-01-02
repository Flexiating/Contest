// Cuộc thi - sắp xếp và tìm kiếm nhị phân, O((N + Q) log N)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> x(n);
    for (int &v : x) cin >> v;

    sort(x.begin(), x.end());

    while (q--) {
        int a, b;
        cin >> a >> b;

        auto dau = lower_bound(x.begin(), x.end(), a);
        auto cuoi = upper_bound(x.begin(), x.end(), b);

        cout << cuoi - dau << '\n';
    }

    return 0;
}
