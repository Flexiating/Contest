// Sai: dùng công thức n! / e với số thực.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    double x = 1;
    for (int i = 1; i <= n; i++) x *= i;

    cout << (long long)fmod(round(x / exp(1)), 1e9 + 7) << '\n';
    return 0;
}
