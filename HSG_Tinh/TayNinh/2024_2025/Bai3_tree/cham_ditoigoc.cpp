// CHẬM: giữ cỡ cây con và cập nhật dọc đường tới gốc, rất lâu khi cây sâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    scanf("%d", &q);

    vector<int> cha = {-1}, co = {1};

    while (q--) {
        char loai;
        int u;
        scanf(" %c %d", &loai, &u);

        if (loai == '?') {
            printf("%d\n", co[u]);
            continue;
        }

        int them = (loai == '+' ? 1 : -co[u]);
        if (loai == '+') cha.push_back(u), co.push_back(1);

        for (int v = u; v != -1; v = cha[v]) co[v] += them;
    }

    return 0;
}
