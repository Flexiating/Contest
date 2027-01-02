// Sai: dùng chu kì 4 nhưng quên trường hợp n chia hết cho 4.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, n;
    cin >> a >> n;

    int ketQua = 1;
    for (int i = 0; i < n % 4; i++) ketQua = ketQua * (a % 10) % 10;

    cout << ketQua << endl;

    return 0;
}
