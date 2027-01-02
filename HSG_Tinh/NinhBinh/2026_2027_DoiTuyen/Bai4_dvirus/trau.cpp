// Trâu: mô phỏng từng giây trên cả dãy, O(N * số giây).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        string s;
        cin >> s;
        int n = s.size(), giay = 0;
        while (true) {
            string m = s;
            for (int y = 0; y < n; y++) for (int x = max(0, y - 9); x <= min(n - 1, y + 9); x++) {
                if (x != y && s[x] - s[y] >= abs(x - y)) m[y] = max(m[y], s[x]);
            }
            if (m == s) break;
            s = m, giay++;
        }
        cout << giay << '\n';
    }
    return 0;
}
