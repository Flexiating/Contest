// Phát quà - O(N log N)
//
// Sắp xếp số quà không giảm rồi đếm các vị trí p có giá trị đúng bằng p.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    sort(a.begin(), a.end());

    int dem = 0;

    for (int i = 0; i < n; i++) {
        if (a[i] == i + 1) dem++;
    }

    cout << dem << '\n';

    return 0;
}
