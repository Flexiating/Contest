// Lời giải trâu: so sánh mọi cặp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n), b(m);
    for (int &x : a) cin >> x;
    for (int &x : b) cin >> x;

    long long dapAn = 0;

    for (int x : a)
        for (int y : b) dapAn += x == y;

    cout << dapAn << endl;

    return 0;
}
