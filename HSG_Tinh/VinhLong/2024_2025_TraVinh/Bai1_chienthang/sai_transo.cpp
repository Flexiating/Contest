// SAI: N * (N + 1) tới 10^32, tràn số 64 bit.

#include <bits/stdc++.h>
using namespace std;

int main() {
    unsigned long long n;
    cin >> n;

    unsigned long long t = n * (n + 1) / 2 % 100'000'000;

    cout << t * t % 100'000'000 << endl;

    return 0;
}
