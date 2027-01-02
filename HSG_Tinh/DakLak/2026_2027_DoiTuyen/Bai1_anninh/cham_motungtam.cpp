// Chậm: với mỗi câu hỏi, duyệt mọi tâm trong đoạn, O(n * q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int q;
    cin >> s >> q;

    int n = s.size();
    vector<int> le(n), chan(n);

    for (int i = 0; i < n; i++) {
        while (i - le[i] >= 0 && i + le[i] < n && s[i - le[i]] == s[i + le[i]]) le[i]++;
        while (i - chan[i] >= 0 && i + 1 + chan[i] < n && s[i - chan[i]] == s[i + 1 + chan[i]]) chan[i]++;
    }

    while (q--) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;

        long long dem = 0;

        for (int i = u; i <= v; i++) {
            dem += min({le[i], i - u + 1, v - i + 1});
            dem += min({chan[i], i - u + 1, v - i});
        }

        cout << dem << '\n';
    }

    return 0;
}
