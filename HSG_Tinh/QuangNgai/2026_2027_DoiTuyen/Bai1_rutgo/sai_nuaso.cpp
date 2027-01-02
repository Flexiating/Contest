// Sai: coi giá trị Grundy của mọi đống là x / 2.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    cin >> q;
    while (q--) {
        long long n, s = 0, a;
        cin >> n;
        while (n--) cin >> a, s ^= a / 2;
        cout << (s ? 'A' : 'B') << '\n';
    }
    return 0;
}
