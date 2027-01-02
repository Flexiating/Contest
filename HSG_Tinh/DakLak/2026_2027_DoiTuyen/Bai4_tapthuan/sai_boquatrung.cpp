// Sai: coi các số bằng nhau chỉ là một phần tử.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, dapAn = 0;
    cin >> n;

    set<long long> s;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        s.insert(x);
    }

    if (s.size() > 20000) {
        cout << 0;
        return 0;
    }

    for (long long m : s) {
        int dem = 0;
        for (long long x : s) dem += m % x == 0;
        dapAn = max(dapAn, dem);
    }

    cout << dapAn << endl;

    return 0;
}
