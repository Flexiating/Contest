// Lời giải trâu: với mỗi chậu đầu, đi sang phải tới khi đủ màu. O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    vector<int> a(n), gap(1'000'001, -1);
    for (int &x : a) scanf("%d", &x);

    int nganNhat = n;

    for (int l = 0; l < n; l++) {
        int soMau = 0;

        for (int r = l; r < n; r++) {
            if (gap[a[r]] != l) gap[a[r]] = l, soMau++;

            if (soMau == m) {
                nganNhat = min(nganNhat, r - l + 1);
                break;
            }
        }
    }

    printf("%d\n", nganNhat);

    return 0;
}
