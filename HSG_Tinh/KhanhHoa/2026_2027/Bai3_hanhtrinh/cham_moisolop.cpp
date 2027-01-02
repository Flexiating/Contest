// Chậm: xét mọi số lớp áo từ 1 tới N.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> c(n + 1, 0);
    for (int i = 1; i < n; i++) cin >> c[i];

    const long long VO_CUNG = LLONG_MAX / 4;
    vector<long long> f(n + 1, VO_CUNG);
    f[0] = 0;
    long long dapAn = VO_CUNG;

    for (int ao = 1; ao <= n; ao++) {
        vector<long long> muaThem(n + 1, VO_CUNG);
        deque<int> q;

        for (int i = 0; i <= n; i++) {
            if (!q.empty() && q.front() < i - ao) q.pop_front();
            long long den = q.empty() ? VO_CUNG : f[q.front()];

            if (i == n) {
                dapAn = min(dapAn, den);
                break;
            }

            f[i] = min(f[i], den + 1);
            muaThem[i] = den + 1 + c[i];

            while (!q.empty() && f[q.back()] >= f[i]) q.pop_back();
            q.push_back(i);
        }

        f = muaThem;
    }

    cout << dapAn << endl;

    return 0;
}
