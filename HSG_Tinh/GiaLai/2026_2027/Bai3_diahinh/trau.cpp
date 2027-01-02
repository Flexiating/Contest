// Trâu: thử mọi dãy con, O(2^n).

#include <bits/stdc++.h>
using namespace std;

int n, ketQua;
int a[100005], w[100005];

void thu(int i, int cuoi, bool dangGiam, int tong) {
    ketQua = max(ketQua, tong);
    for (int j = i; j < n; j++) {
        if (a[j] > cuoi && !dangGiam) thu(j + 1, a[j], false, tong + w[j]);
        if (a[j] < cuoi) thu(j + 1, a[j], true, tong + w[j]);
    }
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        for (int x = a[i]; x; x /= 10) w[i] += x % 10;
    }

    thu(0, 0, false, 0);

    printf("%d\n", ketQua);
    return 0;
}
