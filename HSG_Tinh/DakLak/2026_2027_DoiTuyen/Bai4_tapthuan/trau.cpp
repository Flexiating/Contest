// Lời giải trâu: với mỗi số, đếm mọi số là ước của nó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, dapAn = 0;
    cin >> n;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    for (long long m : a) {
        int dem = 0;
        for (long long x : a) dem += m % x == 0;
        dapAn = max(dapAn, dem);
    }

    cout << dapAn << endl;

    return 0;
}
