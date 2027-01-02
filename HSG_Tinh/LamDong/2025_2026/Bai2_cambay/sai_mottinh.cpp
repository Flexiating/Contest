// Sai: chỉ đánh dấu một vị trí có giá trị lớn nhất và một vị trí có giá trị nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int lon = INT_MIN, nho = INT_MAX, h1 = 0, c1 = 0, h2 = 0, c2 = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int x;
            cin >> x;
            if (x > lon) lon = x, h1 = i, c1 = j;
            if (x < nho) nho = x, h2 = i, c2 = j;
        }
    }

    long long h = n - 1 - (h1 != h2), c = m - 1 - (c1 != c2);
    cout << h * c << endl;

    return 0;
}
