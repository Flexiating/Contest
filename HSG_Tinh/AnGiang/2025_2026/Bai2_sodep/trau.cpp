// Số đẹp - lời giải trâu: duyệt từng số trong đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    int dem = 0;
    cin >> a >> b;

    for (long long x = a; x <= b; x++) {
        string s = to_string(x);
        if (s != string(s.rbegin(), s.rend())) continue;

        bool ok = true;
        for (long long i = 2; i * i <= x && ok; i++) ok = x % i != 0;
        dem += ok;
    }

    cout << dem << '\n';
}
