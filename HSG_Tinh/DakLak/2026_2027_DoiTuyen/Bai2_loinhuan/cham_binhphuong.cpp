// Chậm: với mỗi điểm đầu, kéo dài từng đoạn, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> p(n + 1, 0), truoc(n + 1, LLONG_MIN / 4);

    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        p[i] += p[i - 1];
    }

    long long dapAn = LLONG_MIN;

    for (int i = 3; i <= n; i++) {
        truoc[i] = truoc[i - 1];

        for (int j = i - 3; j >= 0; j -= 3) {
            truoc[i] = max(truoc[i], p[i] - p[j]);
            if (j >= 3) dapAn = max(dapAn, p[i] - p[j] + truoc[j]);
        }
    }

    cout << dapAn << endl;

    return 0;
}
