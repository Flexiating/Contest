// SAI: dừng ngay ở đoạn đủ màu đầu tiên rồi chỉ rút ngắn đầu trái.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    vector<int> a(n), dem(1'000'001, 0);
    for (int &x : a) scanf("%d", &x);

    int soMau = 0, l = 0;
    for (int r = 0; r < n; r++) {
        if (dem[a[r]]++ == 0) soMau++;
        if (soMau < m) continue;

        while (dem[a[l]] > 1) dem[a[l++]]--;
        printf("%d\n", r - l + 1);
        return 0;
    }

    return 0;
}
