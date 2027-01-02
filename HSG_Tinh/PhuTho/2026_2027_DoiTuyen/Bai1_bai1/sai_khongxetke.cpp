// Sai: quên điều kiện hai phần tử được chọn không đứng cạnh nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long s = 0, le = 4e18;
    while (n--) {
        long long a;
        cin >> a;
        s += a;
        if (a % 2) le = min(le, a);
    }
    cout << (s % 2 ? s : le < 4e18 ? s - le : -1) << '\n';
    return 0;
}
