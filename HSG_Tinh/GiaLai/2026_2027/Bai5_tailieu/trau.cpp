// Trâu: thử mọi hoán vị.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> p(n);
    iota(p.begin(), p.end(), 0);

    long long dem = 0;
    do {
        bool dung = true;
        for (int i = 0; i < n; i++) dung &= p[i] != i;
        dem += dung;
    } while (next_permutation(p.begin(), p.end()));

    cout << dem % 1000000007 << '\n';
    return 0;
}
