// SAI: coi 1 là số nguyên tố.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, t = 0;
    cin >> n >> m;
    for (int i = n; i <= m; i++) {
        bool ok = true;
        for (int j = 2; j * j <= i; j++) if (i % j == 0) ok = false;
        if (ok) for (int x = i; x; x /= 10) t += x % 10;
    }
    cout << t << '\n';
}
