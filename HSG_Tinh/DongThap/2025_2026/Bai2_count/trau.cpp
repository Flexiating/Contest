// Bộ ba số nguyên - lời giải trâu O(N^2): đếm trực tiếp hai phía của phần tử giữa.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    long long kq = 0;

    for (int j = 0; j < n; j++) {
        long long t = 0, s = 0;
        for (int i = 0; i < j; i++) t += a[i] < a[j];
        for (int k = j + 1; k < n; k++) s += a[k] > a[j];
        kq += t * s;
    }

    cout << kq << '\n';
}
