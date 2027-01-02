// Lời giải trâu: kiểm tra từng đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, dem = 0;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    for (int l = 0; l < n; l++) {
        for (int r = l; r < n; r++) {
            bool duoc = true;

            for (int i = l; i <= r; i++)
                if (a[i] < a[l] || a[i] > a[r]) duoc = false;

            dem += duoc;
        }
    }

    cout << dem << endl;

    return 0;
}
