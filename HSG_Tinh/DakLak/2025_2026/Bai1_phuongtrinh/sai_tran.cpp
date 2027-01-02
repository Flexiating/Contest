// Sai: lưu hai số vào biến 32 bit, số lớn có thể thành 0.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long x, y;
    cin >> x >> y;

    int a = (int)x, b = (int)y;

    cout << (a != 0 ? "NDN" : b != 0 ? "VN" : "VSN") << endl;

    return 0;
}
