// Sai: chỉ kiểm tra a_i có xuất hiện trong B không (đúng khi mọi số đều là số nguyên tố).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    vector<bool> co(1000001, false);

    for (int j = 0; j < m; j++) {
        int b;
        cin >> b;
        co[b] = true;
    }

    int dapAn = 0;
    for (int x : a) dapAn += x == 1 || !co[x];

    cout << dapAn << endl;

    return 0;
}
