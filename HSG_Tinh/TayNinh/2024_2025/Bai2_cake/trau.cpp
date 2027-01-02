// Lời giải trâu: thử mọi cách chọn bằng quay lui.

#include <bits/stdc++.h>
using namespace std;

int n, m, k;
long long a[300000], totNhat = 0;

void chon(int soBanh, int viTri, long long diem) {
    if (soBanh == k) {
        totNhat = max(totNhat, diem);
        return;
    }

    int cuoi = (soBanh == 0 ? n - 1 : min(n - 1, viTri + m));

    for (int p = viTri + 1; p <= cuoi; p++) chon(soBanh + 1, p, diem + (soBanh + 1) * a[p]);
}

int main() {
    scanf("%d %d %d", &n, &m, &k);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);

    chon(0, -1, 0);

    printf("%lld\n", totNhat);

    return 0;
}
