// Sai: quên đoạn nằm ở cuối xâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, lon = 0, so = 0;
    cin >> n;

    while (n--) {
        string s;
        cin >> s;
        int d = 0;

        for (char c : s) {
            if (c != 'W' && c != 'A' && c != 'R') {
                d++;
            } else {
                if (d > lon) lon = d, so = 1;
                else if (d == lon) so++;
                d = 0;
            }
        }
    }

    if (lon == 0) cout << "NO" << endl;
    else cout << lon << ' ' << so << endl;

    return 0;
}
