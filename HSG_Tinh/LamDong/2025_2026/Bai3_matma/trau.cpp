// Trâu: nhân n lần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, n;
    cin >> a >> n;

    int ketQua = 1;

    for (long long i = 0; i < n; i++) ketQua = ketQua * (a % 10) % 10;

    cout << ketQua << endl;

    return 0;
}
