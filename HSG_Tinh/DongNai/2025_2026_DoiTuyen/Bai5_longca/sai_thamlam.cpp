// SAI: mỗi lồng đi luôn sang lồng trống đầu tiên, không đổi lại.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<char> toi(n, 0);
    int kq = n;

    for (int u = 0; u < n; u++) {
        int k;
        cin >> k;

        bool xong = false;
        while (k--) {
            int v;
            cin >> v;
            if (!xong && !toi[v]) toi[v] = 1, xong = true, kq--;
        }
    }

    cout << kq << endl;

    return 0;
}
