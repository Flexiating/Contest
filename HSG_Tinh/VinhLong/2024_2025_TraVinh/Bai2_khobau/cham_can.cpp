// CHẬM: tìm ước của từng số tới căn bậc hai, O(R * sqrt(R)).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int l, r, dem = 0;
    cin >> l >> r;

    for (int x = l; x <= r; x++) {
        long long tong = x > 1;

        for (int i = 2; i * i <= x; i++) {
            if (x % i == 0) tong += i + (i * i == x ? 0 : x / i);
        }

        dem += tong > x;
    }

    cout << dem << endl;

    return 0;
}
