// Trâu: thử lần lượt các bội của a.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    cin >> a >> b;

    long long x = a;
    while (x % b) x += a;

    cout << x << '\n';
    return 0;
}
