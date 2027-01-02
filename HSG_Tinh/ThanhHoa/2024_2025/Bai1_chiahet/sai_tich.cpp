// Sai: lấy tích a * b thay cho bội chung nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, a, b;
    cin >> n >> a >> b;

    cout << (long long)(n / ((__int128)a * b)) << endl;

    return 0;
}
