// Sai: tính bội chung nhỏ nhất bằng số 64 bit nên bị tràn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    unsigned long long n, a, b;
    cin >> n >> a >> b;

    unsigned long long boiChung = a / __gcd(a, b) * b;

    cout << (boiChung == 0 ? 0 : n / boiChung) << endl;

    return 0;
}
