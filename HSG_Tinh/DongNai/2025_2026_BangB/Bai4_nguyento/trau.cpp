// Số nguyên tố - lời giải trâu O(M^2): thử mọi ước.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, tong = 0;
    cin >> n >> m;

    for (int i = n; i <= m; i++) {
        int uoc = 0;
        for (int j = 1; j <= i; j++) uoc += i % j == 0;

        if (uoc == 2) for (char c : to_string(i)) tong += c - '0';
    }

    cout << tong << '\n';
}
