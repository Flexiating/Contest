// SAI: khi xoá chỉ bỏ riêng đỉnh u, quên các đỉnh trong cây con.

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

        if (loai == '+') cha.push_back(u), co.push_back(1);

        for (int v = u; v != -1; v = cha[v]) co[v] += (loai == '+' ? 1 : -1);
    }

    return 0;
}
