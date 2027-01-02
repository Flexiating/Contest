// Lời giải trâu: làm đúng từng thao tác, mỗi lần duyệt mọi đỉnh.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    scanf("%d", &q);

    vector<int> cha = {-1}, con = {1};

    while (q--) {
        char loai;
        int u;
        scanf(" %c %d", &loai, &u);

        if (loai == '+') {
            cha.push_back(u);
            con.push_back(1);
            continue;
        }

        // trong[v] = 1 nếu v thuộc cây con gốc u.
        vector<char> trong(cha.size(), 0);
        int dem = 0;

        for (int v = u; v < (int)cha.size(); v++) {
            trong[v] = (v == u || (cha[v] >= u && trong[cha[v]]));
            if (!trong[v]) continue;

            dem += con[v];
            if (loai == '-') con[v] = 0;
        }

        if (loai == '?') printf("%d\n", dem);
    }

    return 0;
}
