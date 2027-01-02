// Sai: chỉ xét số lớn nhất của dãy.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, dem = 0;
    cin >> n;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    long long m = *max_element(a.begin(), a.end());
    for (long long x : a) dem += m % x == 0;

    cout << dem << endl;

    return 0;
}
