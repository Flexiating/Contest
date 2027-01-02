// Trâu: gom trọng số của cây con rồi sắp xếp, O(n log n) cho mỗi câu hỏi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n;
    vector<int> w(n + 1);
    vector<vector<int>> con(n + 1);
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 2, p; i <= n; i++) cin >> p, con[p].push_back(i);
    cin >> q;
    while (q--) {
        int v, k;
        cin >> v >> k;
        vector<int> h = {v}, a;
        for (size_t i = 0; i < h.size(); i++) {
            a.push_back(w[h[i]]);
            for (int x : con[h[i]]) h.push_back(x);
        }
        sort(a.begin(), a.end());
        cout << (k <= (int)a.size() ? a[k - 1] : -1) << '\n';
    }
    return 0;
}
