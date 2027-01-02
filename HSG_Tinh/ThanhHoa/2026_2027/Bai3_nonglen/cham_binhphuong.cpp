// Chậm: cố định ngày đầu rồi kéo dài ngày cuối, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    long long dem = 0;

    for (int l = 0; l < n; l++) {
        int caoNhat = a[l];

        for (int r = l; r < n && a[r] >= a[l]; r++) {
            caoNhat = max(caoNhat, a[r]);
            dem += a[r] == caoNhat;
        }
    }

    cout << dem << endl;

    return 0;
}
