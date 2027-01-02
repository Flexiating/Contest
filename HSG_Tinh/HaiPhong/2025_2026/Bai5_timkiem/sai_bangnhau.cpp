// Sai: nhận cả số có số ước bằng số đang xét.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n), f(n, 0), dapAn(n), nganXep;

    for (int i = 0; i < n; i++) {
        cin >> a[i];

        for (int d = 1; 1LL * d * d <= a[i]; d++)
            if (a[i] % d == 0) f[i] += 1LL * d * d == a[i] ? 1 : 2;
    }

    for (int i = n - 1; i >= 0; i--) {
        while (!nganXep.empty() && f[nganXep.back()] < f[i]) nganXep.pop_back();

        dapAn[i] = nganXep.empty() ? -1 : a[nganXep.back()];
        nganXep.push_back(i);
    }

    for (int i = 0; i < n; i++) cout << dapAn[i] << " \n"[i == n - 1];

    return 0;
}
