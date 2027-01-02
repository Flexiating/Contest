// Số kho báu - sàng tổng ước, O(R log R)
//
// Mỗi số i là ước thực sự của 2i, 3i, 4i, ... nên cộng i vào tổng ước của các số đó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int l, r;
    cin >> l >> r;

    vector<int> tongUoc(r + 1, 0);

    for (int i = 1; i <= r; i++) {
        for (int boi = 2 * i; boi <= r; boi += i) tongUoc[boi] += i;
    }

    int dem = 0;

    for (int x = l; x <= r; x++) {
        if (tongUoc[x] > x) dem++;
    }

    cout << dem << endl;

    return 0;
}
