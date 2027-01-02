// Biến đổi - O(N log N): làm đúng hai bước của đề.

#include <bits/stdc++.h>
using namespace std;

void inDay(const vector<int> &a) {
    for (size_t i = 0; i < a.size(); i++) {
        if (i > 0) cout << ' ';
        cout << a[i];
    }

    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x, y;
    cin >> n >> x >> y;

    vector<int> a(n);

    for (int &v : a) {
        cin >> v;

        if (v % 2 != 0) v += x;
        else            v -= y;
    }

    inDay(a);

    sort(a.begin(), a.end());

    inDay(a);

    return 0;
}
