// Lời giải trâu: kiểm tra lần lượt từng x, O(sqrt(N)).

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, dem = 0;
    cin >> n;

    for (long long x = 1; x * x + x < n; x++) {
        long long du = x % 6;
        if ((du * du * du - du) % 6 == 0) dem++;
    }

    cout << dem << endl;

    return 0;
}
