// SAI: chỉ đổi màu, không xoá.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, t = 0;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    for (int i = 0; i < n / 2; i++) t += a[i] != a[n - 1 - i];
    cout << t << '\n' << n << '\n';
}
