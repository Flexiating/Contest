// Sai: chỉ kiểm tra hai số đứng cạnh nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, dem = 1;
    long long truoc = 0;
    cin >> n;

    while (n--) {
        long long a;
        cin >> a;
        long long r = llround(sqrtl(a * truoc));
        if (truoc && r * r == a * truoc) dem++;
        truoc = a;
    }

    cout << dem << '\n';
    return 0;
}
