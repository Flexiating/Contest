// Sai: nhân trước khi chia nên tràn số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    cin >> a >> b;

    cout << (long long)((unsigned long long)a * b) / __gcd(a, b) << '\n';
    return 0;
}
