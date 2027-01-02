// Sai: cho phép hai phần tử liền nhau bằng nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    long long dai = 0, tong = 0, tr = -4e18;
    pair<long long, long long> t = {0, 0};
    while (n--) {
        long long a;
        scanf("%lld", &a);
        if (a >= tr) dai++, tong += a;
        else dai = 1, tong = a;
        t = max(t, {dai, tong}), tr = a;
    }
    printf("%lld\n", t.second);
    return 0;
}
