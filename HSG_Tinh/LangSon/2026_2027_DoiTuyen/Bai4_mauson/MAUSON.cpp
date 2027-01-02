// Trạm Mẫu Sơn - dãy con dài nhất với cây Fenwick, O(N log N)
//
// Gọi f[i] là số trạm nhiều nhất của một dãy kết thúc ở trạm i: f[i] = 1 + max f[j] với j < i và A_j <= A_i - D. Cây Fenwick
// theo độ cao đã nén lưu giá trị f lớn nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long d;
    cin >> n >> d;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    vector<long long> b = a;
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());

    int m = b.size(), ketQua = 0;
    vector<int> cay(m + 1, 0);

    for (long long x : a) {
        int tot = 0;

        // Số độ cao khác nhau không vượt quá x - d.
        int hang = upper_bound(b.begin(), b.end(), x - d) - b.begin();
        for (int p = hang; p > 0; p -= p & -p) tot = max(tot, cay[p]);
        tot++;

        for (int p = lower_bound(b.begin(), b.end(), x) - b.begin() + 1; p <= m; p += p & -p) cay[p] = max(cay[p], tot);
        ketQua = max(ketQua, tot);
    }

    cout << ketQua << '\n';

    return 0;
}
