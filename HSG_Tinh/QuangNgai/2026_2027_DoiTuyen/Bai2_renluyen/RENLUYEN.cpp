// Rèn luyện - dãy con tăng có tổng trọng số lớn nhất, O(n log n)
//
// Gọi f[i] là tổng lớn nhất của một dãy tăng kết thúc ở học sinh i: f[i] = w_i + max f[j] với j < i và v_j < v_i. Cây Fenwick
// theo giá trị v đã nén lưu f lớn nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> v(n), w(n);
    for (int &x : v) cin >> x;
    for (int &x : w) cin >> x;

    vector<int> b = v;
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());

    int m = b.size();
    vector<long long> cay(m + 1, 0);
    long long ketQua = 0;

    for (int i = 0; i < n; i++) {
        int hang = lower_bound(b.begin(), b.end(), v[i]) - b.begin();

        long long tot = 0;
        for (int p = hang; p > 0; p -= p & -p) tot = max(tot, cay[p]);
        tot += w[i];

        for (int p = hang + 1; p <= m; p += p & -p) cay[p] = max(cay[p], tot);
        ketQua = max(ketQua, tot);
    }

    cout << ketQua << '\n';

    return 0;
}
