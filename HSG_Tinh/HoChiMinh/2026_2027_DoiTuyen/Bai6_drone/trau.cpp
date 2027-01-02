// Chi phí giữa các trạm - lời giải trâu O(N^2 log N): tính mọi cặp rồi sắp xếp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    if (n > 6000) return 1;

    vector<long long> x(n), y(n), d;
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++) d.push_back(llabs(x[i] - x[j]) + llabs(y[i] - y[j]));

    sort(d.begin(), d.end());

    for (int i = 0; i < k; i++) cout << d[i] << '\n';
}
