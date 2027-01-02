// SAI: đếm cả số hoàn hảo (tổng ước thực sự bằng chính nó), như 6 và 28.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int l, r, dem = 0;
    cin >> l >> r;

    vector<int> t(r + 1, 0);
    for (int i = 1; i <= r; i++) {
        for (int j = 2 * i; j <= r; j += i) t[j] += i;
    }

    for (int x = l; x <= r; x++) dem += t[x] >= x;

    cout << dem << endl;

    return 0;
}
