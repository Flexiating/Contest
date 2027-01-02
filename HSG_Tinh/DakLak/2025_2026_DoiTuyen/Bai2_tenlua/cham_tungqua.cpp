// Chậm: làm lại bài toán cái túi cho từng tên lửa, O(N^2 P)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, P;
    cin >> n >> P;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    for (int i = 0; i < n; i++) {
        vector<char> f(P, 0);
        f[0] = 1;

        for (int j = 0; j < n; j++) {
            if (j == i) continue;
            for (int s = P - 1; s >= a[j]; s--) f[s] |= f[s - a[j]];
        }

        bool ok = false;
        for (int s = max(0, P - a[i]); s < P; s++) ok |= f[s];
        if (ok) cout << i + 1 << ' ';
    }

    cout << endl;

    return 0;
}
