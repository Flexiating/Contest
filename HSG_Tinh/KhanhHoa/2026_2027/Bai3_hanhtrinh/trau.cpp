// Lời giải trâu: thử mọi trạm nghỉ kế tiếp và cả hai lựa chọn ở mỗi trạm.

#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> c;

long long thu(int i, int ao) {
    if (i + ao >= n) return 0;

    long long totNhat = LLONG_MAX;

    for (int j = i + 1; j <= i + ao; j++) {
        totNhat = min(totNhat, 1 + thu(j, ao));
        totNhat = min(totNhat, 1 + c[j] + thu(j, ao + 1));
    }

    return totNhat;
}

int main() {
    cin >> n;

    c.assign(n + 1, 0);
    for (int i = 1; i < n; i++) cin >> c[i];

    cout << thu(0, 1) << endl;

    return 0;
}
