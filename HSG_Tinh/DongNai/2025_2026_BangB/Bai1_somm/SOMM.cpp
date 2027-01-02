// Số may mắn - O(1): xét chữ số hàng đơn vị.

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    if (n % 10 == 9) cout << 1 << '\n';
    else             cout << 0 << '\n';

    return 0;
}
