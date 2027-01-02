// Lời giải trâu: thử mọi bộ ba, O(n^3).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> h(n);
    for (long long &x : h) cin >> x;

    long long dapAn = 0;

    for (int x = 0; x < n; x++)
        for (int y = x + 1; y < n; y++)
            for (int z = y + 1; z < n; z++)
                if (h[x] < h[y] && h[y] > h[z]) dapAn++;

    cout << dapAn << endl;

    return 0;
}
