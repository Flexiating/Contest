// Sai: nhận cả x có x^2 + x bằng đúng N.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;

    long long x = sqrtl((long double)n) + 1;
    while (x > 0 && x * x + x > n) x--;

    cout << x << endl;

    return 0;
}
