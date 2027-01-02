// Sai: dùng int 32 bit để lưu kết quả.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, x;
    cin >> n >> m;

    vector<int> dem(1000001, 0);

    while (n--) {
        cin >> x;
        dem[x]++;
    }

    unsigned dapAn = 0;

    while (m--) {
        cin >> x;
        dapAn += dem[x];
    }

    cout << (int)dapAn << endl;

    return 0;
}
