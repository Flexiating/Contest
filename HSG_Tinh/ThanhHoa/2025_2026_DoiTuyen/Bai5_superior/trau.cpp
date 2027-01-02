// Trâu: so sánh từng cặp học sinh, O(N^2 K)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> M(k);
    for (int &x : M) cin >> x;

    vector<vector<int>> a(n, vector<int>(k));

    for (auto &d : a) {
        for (int &x : d) cin >> x;
    }

    for (int i = 0; i < n; i++) {
        int dem = 0;

        for (int j = 0; j < n; j++) {
            bool ok = i != j;
            for (int t = 0; t < k; t++) ok &= a[i][t] >= a[j][t];
            dem += ok;
        }

        cout << dem << '\n';
    }

    return 0;
}
