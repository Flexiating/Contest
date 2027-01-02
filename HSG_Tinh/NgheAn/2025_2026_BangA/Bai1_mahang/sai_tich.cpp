// Sai: dùng tích a * b thay cho bội chung nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b, n;
    cin >> a >> b >> n;

    long long trai = 0, phai = 4000000000000000000LL;

    while (phai - trai > 1) {
        long long x = trai + (phai - trai) / 2;
        long long tot = x - x / a - x / b + x / (a * b);

        if (tot >= n)
            phai = x;
        else
            trai = x;
    }

    cout << phai << endl;

    return 0;
}
