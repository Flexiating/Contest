// Chậm: với mỗi đỉnh y, đếm lại hai bên bằng vòng lặp, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> h(n);
    for (long long &x : h) cin >> x;

    long long dapAn = 0;

    for (int y = 0; y < n; y++) {
        long long trai = 0, phai = 0;

        for (int x = 0; x < y; x++) trai += h[x] < h[y];
        for (int z = y + 1; z < n; z++) phai += h[z] < h[y];

        dapAn += trai * phai;
    }

    cout << dapAn << endl;

    return 0;
}
