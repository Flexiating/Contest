// Lời giải trâu: thử mọi cách xếp cặp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n), b(n);
    for (int &x : a) cin >> x;
    for (int &x : b) cin >> x;

    if (n > 9) return 1;

    sort(b.begin(), b.end());
    int totNhat = 0;

    do {
        int thang = 0;
        for (int i = 0; i < n; i++) thang += b[i] > a[i];
        totNhat = max(totNhat, thang);
    } while (next_permutation(b.begin(), b.end()));

    cout << totNhat << endl;

    return 0;
}
