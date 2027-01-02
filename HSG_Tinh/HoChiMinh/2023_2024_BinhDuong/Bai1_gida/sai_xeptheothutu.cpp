// SAI: sắp hai đội rồi cho người thứ i gặp người thứ i.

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

    int dem = 0;
    for (int i = 0; i < n; i++) dem += b[i] > a[i];

    cout << dem << endl;

    return 0;
}
