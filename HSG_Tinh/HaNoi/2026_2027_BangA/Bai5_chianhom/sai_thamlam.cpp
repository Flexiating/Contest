// SAI: tham lam, cứ cắt được là cắt.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    map<int, int> dau, cuoi;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        if (!dau.count(a[i])) dau[a[i]] = i;
        cuoi[a[i]] = i;
    }

    int l = 0, nhom = 0;

    for (int r = 0; r < n; r++) {
        bool dung = true;

        for (int i = l; i <= r; i++) {
            if (dau[a[i]] < l && cuoi[a[i]] > r) dung = false;
        }

        if (dung) {
            nhom++;
            l = r + 1;
        }
    }

    cout << nhom << '\n';
}
