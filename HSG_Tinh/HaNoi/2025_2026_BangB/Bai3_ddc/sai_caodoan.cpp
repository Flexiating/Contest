// SAI: không tách khúc ở các số bị loại, nên đếm cả đoạn có bốn giá trị.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    long long dapAn = 0;

    for (int e = 0; e < 4; e++) {
        map<pair<int, int>, long long> dem;
        int c[4] = {0, 0, 0, 0}, v[3], k = 0;

        for (int i = 0; i < 4; i++) {
            if (i != e) v[k++] = i;
        }

        dem[{0, 0}] = 1;

        for (int x : a) {
            if (x == e) continue;
            c[x]++;
            dapAn += dem[{c[v[1]] - c[v[0]], c[v[2]] - c[v[0]]}]++;
        }
    }

    cout << dapAn << '\n';
}
