// Thành phần vòng - DSU, O((N + M) log N)
//
// Một thành phần liên thông là vòng khi mọi đỉnh của nó có đúng hai đỉnh kề. Với mỗi thành phần,
// lưu số đỉnh và số đỉnh có bậc 2. Thành phần là vòng khi hai số này bằng nhau.
//
// Thêm cạnh (u, v): trừ các thành phần cũ khỏi kết quả nếu đang là vòng, cập nhật bậc, gộp
// hai thành phần, rồi cộng lại nếu thành phần mới là vòng.

#include <bits/stdc++.h>
using namespace std;

vector<int> cha, soDinh, soBac2, bac;

int timGoc(int x) {
    while (cha[x] != x) {
        cha[x] = cha[cha[x]];
        x = cha[x];
    }

    return x;
}

bool laVong(int goc) {
    return soBac2[goc] == soDinh[goc];
}

void tangBac(int u, int goc) {
    if (bac[u] == 2) soBac2[goc]--;
    bac[u]++;
    if (bac[u] == 2) soBac2[goc]++;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    cha.resize(n + 1);
    iota(cha.begin(), cha.end(), 0);
    soDinh.assign(n + 1, 1);
    soBac2.assign(n + 1, 0);
    bac.assign(n + 1, 0);

    int dapAn = 0;

    while (m--) {
        int u, v;
        cin >> u >> v;

        int x = timGoc(u);
        int y = timGoc(v);

        dapAn -= laVong(x);
        if (x != y) dapAn -= laVong(y);

        tangBac(u, x);
        tangBac(v, y);

        if (x != y) {
            if (soDinh[x] < soDinh[y]) swap(x, y);

            cha[y] = x;
            soDinh[x] += soDinh[y];
            soBac2[x] += soBac2[y];
        }

        dapAn += laVong(x);

        cout << dapAn << '\n';
    }

    return 0;
}
