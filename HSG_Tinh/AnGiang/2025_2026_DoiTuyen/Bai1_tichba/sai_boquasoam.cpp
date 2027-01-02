// SAI: chỉ lấy ba số lớn nhất, quên trường hợp hai số âm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);

    vector<int> a(n);
    for (int &x : a) scanf("%d", &x);

    while (q--) {
        int l, r;
        scanf("%d %d", &l, &r);

        vector<int> b(a.begin() + l - 1, a.begin() + r);
        partial_sort(b.begin(), b.begin() + 3, b.end(), greater<int>());

        printf("%lld\n", 1LL * b[0] * b[1] * b[2]);
    }

    return 0;
}
