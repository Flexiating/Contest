// Mật mã - luỹ thừa nhanh theo mô đun 10, O(log n)

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, n;
    cin >> a >> n;

    int coSo = a % 10;
    int ketQua = 1;

    while (n > 0) {
        if (n % 2 == 1) ketQua = ketQua * coSo % 10;

        coSo = coSo * coSo % 10;
        n /= 2;
    }

    cout << ketQua << endl;

    return 0;
}
