// Sai: khi k = -1 chỉ nâng vừa đủ qua chướng ngại vật đang gặp, rồi lại nâng tiếp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> h(n + 1);
    long long tong = 0, caoNhat = 0, cao = 0, nangDan = 0, dapAn;

    for (int i = 1; i <= n; i++) {
        cin >> h[i];
        tong += h[i];
        caoNhat = max(caoNhat, h[i]);
        cao = max(cao, h[i]);
        nangDan += cao;
    }

    dapAn = caoNhat * n;
    if (k == -1) dapAn = nangDan;

    if (k == 1) {
        cao = 0;

        for (int i = 1; i <= n; i++) {
            cao = max(cao, h[i]);
            dapAn = min(dapAn, cao * i + caoNhat * (n - i));
        }
    }

    cout << dapAn - tong << endl;

    return 0;
}
