// Sai: lấy tích các số của B rồi tính ước chung, tích bị tràn số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    unsigned long long tich = 1;

    for (int j = 0; j < m; j++) {
        unsigned long long b;
        cin >> b;
        tich *= b;
    }

    int dapAn = 0;
    for (int x : a) dapAn += __gcd(tich, (unsigned long long)x) == 1;

    cout << dapAn << endl;

    return 0;
}
