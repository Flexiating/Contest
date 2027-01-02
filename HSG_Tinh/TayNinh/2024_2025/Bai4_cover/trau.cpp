// Lời giải trâu: với mỗi truy vấn, tính số đoạn ít nhất để phủ tới hết từng đoạn,
// lặp tới khi không cải thiện được nữa.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d", &n);

    vector<int> l(n), r(n);
    for (int i = 0; i < n; i++) scanf("%d %d", &l[i], &r[i]);

    scanf("%d", &q);

    while (q--) {
        int a, b;
        scanf("%d %d", &a, &b);

        const int VO_CUNG = 1e9;
        vector<int> f(n, VO_CUNG);

        for (bool doi = true; doi;) {
            doi = false;

            for (int i = 0; i < n; i++) {
                int tot = (l[i] <= a && a <= r[i] ? 1 : VO_CUNG);

                for (int j = 0; j < n; j++) {
                    if (f[j] < VO_CUNG && l[i] <= r[j] + 1) tot = min(tot, f[j] + 1);
                }

                if (tot < f[i]) f[i] = tot, doi = true;
            }
        }

        int ketQua = VO_CUNG;
        for (int i = 0; i < n; i++) if (r[i] >= b) ketQua = min(ketQua, f[i]);

        printf("%d\n", ketQua == VO_CUNG ? -1 : ketQua);
    }

    return 0;
}
