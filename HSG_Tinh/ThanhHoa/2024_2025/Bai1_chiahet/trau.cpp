// Trâu: thử từng số từ 1 tới n.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, a, b;
    cin >> n >> a >> b;

    long long dapAn = 0;

    for (long long x = 1; x <= n; x++) {
        if (x % a == 0 && x % b == 0) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
