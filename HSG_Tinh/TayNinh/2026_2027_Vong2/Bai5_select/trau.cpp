// Chọn không kề nhau - lời giải trâu: thử mọi cách chọn.

#include <bits/stdc++.h>
using namespace std;

int n;
long long b;
long long c[505];
int v[505], kq;

void thu(int i, long long con, int gt) {
    kq = max(kq, gt);

    for (int j = i; j < n; j++) {
        if (c[j] <= con) thu(j + 2, con - c[j], gt + v[j]);
    }
}

int main() {
    cin >> n >> b;
    for (int i = 0; i < n; i++) cin >> c[i] >> v[i];
    thu(0, b, 0);
    cout << kq << '\n';
}
