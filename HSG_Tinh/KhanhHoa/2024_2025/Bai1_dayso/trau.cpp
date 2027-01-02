// Trâu: tính lại tổng các số đã tìm được ở mỗi bước, O(N^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> a;

    for (int i = 1; i <= n; i++) {
        long long b;
        cin >> b;

        long long tong = 0;
        for (long long x : a) tong += x;

        a.push_back(b * i - tong);
    }

    for (long long x : a) cout << x << ' ';
    cout << endl;

    return 0;
}
