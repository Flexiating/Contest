// Robot vận chuyển - lời giải trâu O(N * L): mô phỏng từ mọi vị trí.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, dem = 0;
    string s;
    cin >> n >> k >> s;
    set<int> cam;
    for (int i = 0, x; i < k; i++) cin >> x, cam.insert(x);

    for (int d = 1; d <= n; d++) {
        int p = d;
        bool ok = !cam.count(p);

        for (char c : s) {
            p += c == 'R' ? 1 : -1;
            if (p < 1 || p > n || cam.count(p)) { ok = false; break; }
        }

        dem += ok;
    }

    cout << dem << '\n';
}
