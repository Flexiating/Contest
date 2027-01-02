// Mã hoá không gian - lời giải trâu O(N): đếm thừa số 5 của từng số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, t = 0;
    cin >> n;
    for (long long i = 5; i <= n; i += 5) for (long long x = i; x % 5 == 0; x /= 5) t++;
    cout << t % 1000000007 << '\n';
}
