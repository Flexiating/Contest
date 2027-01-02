// Sai: đếm cả các đoạn có số lẻ nhiều hơn số chẵn k phần tử.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, a;
    cin >> n >> k;
    vector<int> c(2 * n + 1);
    int s = n;
    c[s]++;
    long long kq = 0;
    while (cin >> a) {
        s += a % 2 ? -1 : 1;
        if (s >= k) kq += c[s - k];
        if (k && s + k < (int)c.size()) kq += c[s + k];
        c[s]++;
    }
    cout << kq << '\n';
    return 0;
}
