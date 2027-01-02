// Sai: đếm cả cứ điểm cao bằng đỉnh ở giữa.

#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> cay;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    vector<long long> h(n);
    for (long long &x : h) cin >> x;

    vector<long long> daSap = h;
    sort(daSap.begin(), daSap.end());

    cay.assign(n + 1, 0);
    long long dapAn = 0;

    for (int y = 0; y < n; y++) {
        int tatCa = upper_bound(daSap.begin(), daSap.end(), h[y]) - daSap.begin();
        long long trai = 0;

        for (int i = tatCa; i > 0; i -= i & -i) trai += cay[i];

        dapAn += trai * (tatCa - 1 - trai);

        for (int i = tatCa; i <= n; i += i & -i) cay[i]++;
    }

    cout << dapAn << endl;

    return 0;
}
