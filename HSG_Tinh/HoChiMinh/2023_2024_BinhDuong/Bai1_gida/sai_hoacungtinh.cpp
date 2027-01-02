// SAI: tính trận hoà là thắng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n), b(n);
    for (int &x : a) cin >> x;
    for (int &x : b) cin >> x;

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    int i = 0;
    for (int x : b) i += x >= a[i];

    cout << i << endl;

    return 0;
}
