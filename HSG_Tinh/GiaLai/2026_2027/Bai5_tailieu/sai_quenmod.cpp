// Sai: chỉ lấy phần dư ở bước cuối nên tràn số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    unsigned long long n, a = 1, b = 0;
    cin >> n;

    for (unsigned long long i = 2; i <= n; i++) {
        unsigned long long c = (i - 1) * (a + b);
        a = b, b = c;
    }

    cout << b % 1000000007 << '\n';
    return 0;
}
