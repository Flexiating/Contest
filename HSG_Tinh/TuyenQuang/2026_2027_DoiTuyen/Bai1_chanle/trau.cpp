// Trâu: thử mọi đoạn, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    long long kq = 0;
    for (int i = 0; i < n; i++) {
        int d = 0;
        for (int j = i; j < n; j++) d += a[j] % 2 ? -1 : 1, kq += d == k;
    }
    cout << kq << '\n';
    return 0;
}
