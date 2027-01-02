// Số đẹp - viết K + 1 ở hệ nhị phân, O(log K)
//
// Có 2 số đẹp dài 1, 4 số dài 2, 8 số dài 3... Coi chữ số 5 là bit 0 và chữ số 8 là bit 1. Khi viết
// K + 1 ở hệ nhị phân rồi bỏ bit 1 đầu tiên, phần còn lại chính là số đẹp thứ K:
//   K = 1: 10 -> 0 -> 5;   K = 2: 11 -> 1 -> 8;   K = 3: 100 -> 00 -> 55.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k;
    cin >> k;
    k++;

    string dapAn;

    while (k > 1) {
        dapAn += k % 2 == 0 ? '5' : '8';
        k /= 2;
    }

    reverse(dapAn.begin(), dapAn.end());

    cout << dapAn << endl;

    return 0;
}
