// Sai: các thay đổi trong một giây tác động ngay tới virus đứng sau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        string s;
        cin >> s;
        int n = s.size(), giay = 0;
        for (bool doi = true; doi; giay += doi) {
            doi = false;
            for (int y = 0; y < n; y++) {
                char m = s[y];
                for (int x = max(0, y - 9); x <= min(n - 1, y + 9); x++) if (x != y && s[x] - s[y] >= abs(x - y)) m = max(m, s[x]);
                doi |= m != s[y];
                s[y] = m;
            }
        }
        cout << giay << '\n';
    }
    return 0;
}
