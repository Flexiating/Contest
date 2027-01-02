// Nguyên tố - sàng đếm ước và tổng cộng dồn, O(MAX log MAX + T)

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1'000'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Mỗi số i góp một ước cho mọi bội của nó.
    vector<int> soUoc(MAX + 1, 0);

    for (int i = 1; i <= MAX; i++) {
        for (int boi = i; boi <= MAX; boi += i) soUoc[boi]++;
    }

    // Số nguyên tố là số có đúng hai ước, nên soUoc dùng được luôn để kiểm tra.
    vector<int> dem(MAX + 1, 0);

    for (int i = 1; i <= MAX; i++) {
        bool dacBiet = (soUoc[soUoc[i]] == 2);
        dem[i] = dem[i - 1] + dacBiet;
    }

    int t;
    cin >> t;

    while (t--) {
        int x, y;
        cin >> x >> y;

        cout << dem[y] - dem[x - 1] << '\n';
    }

    return 0;
}
