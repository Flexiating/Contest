// SAI: cộng mọi số dương, không để ý Sóc có nhảy qua được dãy số âm dài hay không.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    long long tong = 0;

    while (n--) {
        long long a;
        cin >> a;
        tong += max(a, 0LL);
    }

    cout << tong << endl;

    return 0;
}
