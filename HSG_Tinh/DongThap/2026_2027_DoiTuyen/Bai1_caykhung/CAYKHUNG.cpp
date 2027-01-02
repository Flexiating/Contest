// Cây khung GCD - O(A log A)
//
// Thuật toán Kruskal: xét các trọng số g từ lớn tới nhỏ. Các số chia hết cho g nối
// với nhau được bằng cạnh có trọng số ít nhất là g; những cạnh lớn hơn g đã được
// xét trước, nên mỗi lần nối được hai nhóm ở bước này thì cộng đúng g.
//
// Hợp nhất theo giá trị: các đỉnh có cùng giá trị x được nối với nhau bằng cạnh x.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1'000'000;

int cha[MAX + 1];

int goc(int x) {
    while (cha[x] != x) {
        cha[x] = cha[cha[x]];
        x = cha[x];
    }

    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> dem(MAX + 1, 0);

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        dem[x]++;
    }

    iota(cha, cha + MAX + 1, 0);

    long long dapAn = 0;

    for (int g = MAX; g >= 1; g--) {
        if (dem[g] > 1) dapAn += (long long) (dem[g] - 1) * g;

        int dau = 0;   // gốc của nhóm đang gom

        for (int x = g; x <= MAX; x += g) {
            if (dem[x] == 0) continue;

            int r = goc(x);

            if (dau == 0) {
                dau = r;
            } else if (r != dau) {
                cha[r] = dau;
                dapAn += g;
            }
        }
    }

    cout << dapAn << '\n';

    return 0;
}
