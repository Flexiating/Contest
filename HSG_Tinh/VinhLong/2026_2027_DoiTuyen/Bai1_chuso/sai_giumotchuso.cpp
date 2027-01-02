// SAI: mỗi bước chỉ giữ một chữ số khác 0 cuối cùng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, t = 1;
    cin >> n;
    for (long long i = 1; i <= n; i++) { t *= i; while (t % 10 == 0) t /= 10; t %= 10; }
    cout << t << '\n';
}
