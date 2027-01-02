// SAI: khi có nhiều đoạn dài bằng nhau thì lấy đoạn đầu tiên, không so tổng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    vector<long long> tong(n + 1, 0);
    vector<int> dau(1001, 0);
    long long dai = 0, dapAn = 0;

    for (int i = 1; i <= n; i++) {
        int x;
        scanf("%d", &x);
        tong[i] = tong[i - 1] + x;

        if (dau[x] == 0) dau[x] = i;

        if (i - dau[x] + 1 > dai) {
            dai = i - dau[x] + 1;
            dapAn = tong[i] - tong[dau[x] - 1];
        }
    }

    printf("%lld %lld\n", dai, dapAn);

    return 0;
}
