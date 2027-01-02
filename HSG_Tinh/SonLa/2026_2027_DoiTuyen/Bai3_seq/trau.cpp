// Trâu: thử mọi đoạn và kiểm tra lại từ đầu, O(N^3).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    pair<int, long long> t = {0, 0};
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        bool ok = true;
        long long s = a[i];
        for (int k = i + 1; k <= j; k++) ok &= a[k] > a[k - 1], s += a[k];
        if (ok) t = max(t, {j - i + 1, s});
    }
    cout << t.second << '\n';
    return 0;
}
