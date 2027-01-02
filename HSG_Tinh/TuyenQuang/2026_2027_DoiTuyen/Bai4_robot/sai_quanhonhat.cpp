// Sai: lấy quả lớn nhất cho một lô, các lô còn lại là k - 1 quả nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());
    cout << accumulate(a.begin(), a.begin() + k - 1, a[n - 1]) << '\n';
    return 0;
}
