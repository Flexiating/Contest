// Sai: không lật khối, chỉ cộng mọi khối của một thành phần liên thông mà không xét bậc.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);

    while (t--) {
        int n;
        scanf("%d", &n);
        int g[5] = {0, 1, 2, 3, 4};
        long long tong[5] = {};

        while (n--) {
            int x, v, y;
            scanf("%d %d %d", &x, &v, &y);
            int a = g[x], b = g[y];
            if (a != b) {
                tong[a] += tong[b], tong[b] = 0;
                for (int &k : g) if (k == b) k = a;
            }
            tong[a] += v;
        }
        printf("%lld\n", *max_element(tong, tong + 5));
    }
    return 0;
}
