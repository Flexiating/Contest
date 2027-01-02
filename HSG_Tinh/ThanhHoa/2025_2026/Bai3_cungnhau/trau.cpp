// Trâu: tính ước chung lớn nhất của mọi cặp, O(nm log)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n), b(m);
    for (int &x : a) cin >> x;
    for (int &x : b) cin >> x;

    int dapAn = 0;

    for (int x : a) {
        bool ok = true;

        for (int y : b) {
            if (__gcd(x, y) != 1) {
                ok = false;
                break;
            }
        }

        dapAn += ok;
    }

    cout << dapAn << endl;

    return 0;
}
