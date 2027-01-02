// Sai: lấy tích x * y thay cho bội chung nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, x, y;
    cin >> n >> x >> y;

    cout << (long long)(n / ((__int128)x * y)) << endl;

    return 0;
}
