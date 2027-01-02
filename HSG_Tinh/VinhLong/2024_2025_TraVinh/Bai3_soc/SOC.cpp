// Sóc - quy hoạch động, O(N * K)
//
// f[i]: tổng lớn nhất khi Sóc đang dừng ở bậc i, với f[0] = 0:
//     f[i] = a[i] + max(f[i - 1], f[i - 2], ..., f[i - K]).
// Sóc có thể kết thúc ở bậc bất kì nên kết quả là số lớn nhất trong các f[i].

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> f(n + 1, 0);
    long long totNhat = 0;

    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;

        long long truoc = f[i - 1];
        for (int j = max(0, i - k); j < i; j++) truoc = max(truoc, f[j]);

        f[i] = truoc + a;
        totNhat = max(totNhat, f[i]);
    }

    cout << totNhat << endl;

    return 0;
}
