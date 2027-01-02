// Sai: khi có nhiều đoạn dài bằng nhau thì lấy đoạn đầu tiên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    long long dai = 0, tong = 0, td = 0, kq = 0, tr = -4e18;
    while (n--) {
        long long a;
        scanf("%lld", &a);
        if (a > tr) dai++, tong += a;
        else dai = 1, tong = a;
        if (dai > td) td = dai, kq = tong;
        tr = a;
    }
    printf("%lld\n", kq);
    return 0;
}
