// Trâu: tính giá trị Grundy theo định nghĩa, O(max a ^ 2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> g(2001);
    for (int x = 2; x <= 2000; x++) {
        vector<bool> co(x + 1);
        for (int b = 1; b <= x / 2; b++) co[g[x - b]] = true;
        while (co[g[x]]) g[x]++;
    }

    int q;
    cin >> q;
    while (q--) {
        long long n, s = 0, a;
        cin >> n;
        while (n--) {
            cin >> a;
            if (a > 2000) return 0;
            s ^= g[a];
        }
        cout << (s ? 'A' : 'B') << '\n';
    }
    return 0;
}
