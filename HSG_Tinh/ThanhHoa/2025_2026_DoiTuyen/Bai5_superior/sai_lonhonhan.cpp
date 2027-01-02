// Sai: đòi hỏi điểm mọi bài phải lớn hơn hẳn.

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
            bool ok = true;
            for (int t = 0; t < k && ok; t++) ok = a[i][t] > a[j][t];
            dem += ok;
        }

        cout << dem << '\n';
    }

    return 0;
}
