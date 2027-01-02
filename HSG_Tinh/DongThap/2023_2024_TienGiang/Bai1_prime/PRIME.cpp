// Ước nguyên tố - sàng, O(MAX log log MAX + n)
//
// demUoc[x] là số ước nguyên tố khác nhau của x. Khi gặp số nguyên tố p trong sàng,
// cộng 1 cho mọi bội của p.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1'000'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> demUoc(MAX + 1, 0);

    for (int p = 2; p <= MAX; p++) {
        if (demUoc[p] != 0) continue;    // p có ước nguyên tố nhỏ hơn nên là hợp số

        for (int boi = p; boi <= MAX; boi += p) demUoc[boi]++;
    }

    int n;
    cin >> n;

    int dapAn = 0, nhieuNhat = 0;

    while (n--) {
        int x;
        cin >> x;

        // So sánh lớn hơn hẳn để giữ số đứng trước khi bằng nhau.
        if (demUoc[x] > nhieuNhat) {
            nhieuNhat = demUoc[x];
            dapAn = x;
        }
    }

    cout << dapAn << endl;

    return 0;
}
