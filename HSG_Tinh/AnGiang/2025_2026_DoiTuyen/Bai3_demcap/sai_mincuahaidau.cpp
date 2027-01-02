// SAI: lấy min của hai đầu thay cho min của cả đoạn. Khi đó vế trái là
// a_i khi a_i >= a_j, và 2 * a_i - a_j khi a_i < a_j.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long k;
    scanf("%d %lld", &n, &k);

    vector<long long> a(n);
    for (long long &x : a) scanf("%lld", &x);

    long long ketQua = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) ketQua += a[i] + min(a[i], a[j]) - a[j] <= k;
    }

    printf("%lld\n", ketQua);

    return 0;
}
