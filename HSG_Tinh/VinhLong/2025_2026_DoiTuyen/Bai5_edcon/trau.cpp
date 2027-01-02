// Lời giải trâu: thử mọi dãy con. N <= 22.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    if (n > 22) return 1;

    long long totNhat = 0;

    for (int mat = 0; mat < (1 << n); mat++) {
        vector<long long> b;
        for (int i = 0; i < n; i++) {
            if (mat >> i & 1) b.push_back(a[i]);
        }

        size_t i = 0;
        while (i + 1 < b.size() && b[i] < b[i + 1]) i++;
        size_t dinh = i;
        while (i + 1 < b.size() && b[i] > b[i + 1]) i++;

        if (dinh > 0 && dinh + 1 < b.size() && i + 1 == b.size()) {
            totNhat = max(totNhat, accumulate(b.begin(), b.end(), 0LL));
        }
    }

    cout << totNhat << endl;

    return 0;
}
