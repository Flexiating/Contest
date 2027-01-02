// SAI: chỉ đếm số nguyên tố và bình phương của số nguyên tố, sót các số như 16 = 2^4.

#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MAX = 1'000'000;

    vector<int> hopSo(MAX + 1, 0), dem(MAX + 1, 0);

    for (long long i = 2; i <= MAX; i++) {
        if (hopSo[i]) continue;

        dem[i]++;
        if (i * i <= MAX) dem[i * i]++;
        for (long long j = i * i; j <= MAX; j += i) hopSo[j] = 1;
    }

    for (int i = 1; i <= MAX; i++) dem[i] += dem[i - 1];

    int t;
    scanf("%d", &t);

    while (t--) {
        int x, y;
        scanf("%d %d", &x, &y);
        printf("%d\n", dem[y] - dem[x - 1]);
    }

    return 0;
}
