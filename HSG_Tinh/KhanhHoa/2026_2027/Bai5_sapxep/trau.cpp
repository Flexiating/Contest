// Lời giải trâu: sắp xếp thật với từng câu hỏi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int soCau;
    cin >> soCau;

    while (soCau--) {
        long long n, k, x, d;
        cin >> n >> k >> x >> d;

        vector<pair<long long, long long>> ds;

        for (long long i = 0; i <= n; i++) {
            long long thuTu = (i % k - x + k) % k;    // màu X đứng đầu
            ds.push_back({thuTu, -i});
        }

        sort(ds.begin(), ds.end());
        cout << -ds[d - 1].second << '\n';
    }

    return 0;
}
