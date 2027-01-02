// Sai: đếm các thành phần có chu trình, không kiểm tra mọi đỉnh có đúng hai đỉnh kề.

#include <bits/stdc++.h>
using namespace std;

vector<int> cha;

int timGoc(int x) {
    while (cha[x] != x) x = cha[x] = cha[cha[x]];
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    cha.resize(n + 1);
    iota(cha.begin(), cha.end(), 0);
    vector<char> coVong(n + 1, 0);
    int dapAn = 0;

    while (m--) {
        int u, v;
        cin >> u >> v;
        int x = timGoc(u), y = timGoc(v);

        if (x == y) {
            dapAn += !coVong[x];
            coVong[x] = 1;
        } else {
            dapAn -= coVong[x] && coVong[y];
            cha[y] = x;
            coVong[x] |= coVong[y];
        }

        cout << dapAn << '\n';
    }

    return 0;
}
