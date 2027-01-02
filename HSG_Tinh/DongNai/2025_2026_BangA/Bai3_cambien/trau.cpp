// Cảm biến - lời giải trâu O(N^3): chọn j < k < p, đếm số i phù hợp đứng trước j.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    vector<int> truoc(101, 0);
    long long dem = 0;

    for (int j = 0; j < n; j++) {
        for (int k = j + 1; k < n; k++) {
            for (int p = k + 1; p < n; p++) {
                int can = a[p] - a[j] - a[k];
                if (can > 0) dem += truoc[can];
            }
        }

        truoc[a[j]]++;
    }

    cout << dem << '\n';
}
