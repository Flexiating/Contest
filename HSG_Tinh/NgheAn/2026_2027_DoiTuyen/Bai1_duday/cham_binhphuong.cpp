// Chậm: quy hoạch động nhưng duyệt mọi lần nhảy, O(N^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> h(n), thuTu(n), f(n, 1);
    for (int &x : h) cin >> x;

    iota(thuTu.begin(), thuTu.end(), 0);
    sort(thuTu.begin(), thuTu.end(), [&](int a, int b) { return h[a] > h[b]; });

    for (int i : thuTu) {
        for (int huong : {-1, 1}) {
            int caoNhat = h[i];

            for (int j = i + huong; j >= 0 && j < n; j += huong) {
                if (h[j] > caoNhat) {
                    f[i] = max(f[i], f[j] + 1);
                    caoNhat = h[j];
                }
            }
        }
    }

    cout << *max_element(f.begin(), f.end()) << endl;

    return 0;
}
