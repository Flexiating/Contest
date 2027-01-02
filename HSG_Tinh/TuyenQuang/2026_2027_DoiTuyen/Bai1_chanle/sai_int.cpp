// Sai: lưu kết quả bằng kiểu int nên bị tràn số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, a;
    cin >> n >> k;
    vector<int> c(2 * n + 1);
    int s = n;
    c[s]++;
    unsigned kq = 0;
    while (cin >> a) {
        s += a % 2 ? -1 : 1;
        if (s >= k) kq += c[s - k];
        c[s]++;
    }
    cout << (int)kq << '\n';
    return 0;
}
