// SAI: đếm các lồng không có cầu đi vào.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<char> co(n, 0);

    for (int u = 0; u < n; u++) {
        int k;
        cin >> k;
        while (k--) {
            int v;
            cin >> v;
            co[v] = 1;
        }
    }

    cout << count(co.begin(), co.end(), 0) << endl;

    return 0;
}
