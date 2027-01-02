// Trâu: từ mỗi học sinh nhìn sang hai phía, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    while (q--) {
        int n;
        cin >> n;
        vector<int> h(n);
        for (int &x : h) cin >> x;
        for (int i = 0; i < n; i++) {
            int dem = 0;
            for (int j = i + 1; j < n && h[j] <= h[i]; j++) dem += h[j] == h[i];
            for (int j = i - 1; j >= 0 && h[j] <= h[i]; j--) dem += h[j] == h[i];
            cout << dem << ' ';
        }
        cout << '\n';
    }
    return 0;
}
