// Sai: chỉ tìm đoạn mà mọi màu xuất hiện chẵn lần, quên miếng làm mái.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, matNa = 0, dapAn = 0;
        cin >> n;

        unordered_map<int, int> dau = {{0, 0}};

        for (int r = 1; r <= n; r++) {
            int mau;
            cin >> mau;
            matNa ^= 1 << mau;

            if (dau.count(matNa))
                dapAn = max(dapAn, (r - dau[matNa]) / 2);
            else
                dau[matNa] = r;
        }

        cout << dapAn << '\n';
    }

    return 0;
}
