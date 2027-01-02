// Cặp ghép trên cây - lời giải trâu O(N * Q): mỗi truy vấn duyệt lại thành phần.

#include <bits/stdc++.h>
using namespace std;

vector<set<int>> ke;
int kq;

bool duyet(int u, int p) {   // trả về true nếu u còn trống
    bool ghep = false;
    for (int v : ke[u]) if (v != p && duyet(v, u)) ghep = true;
    kq += ghep;
    return !ghep;
}

int main() {
    int n, q;
    cin >> n;
    ke.resize(n + 1);
    for (int u = 1, d, v; u <= n; u++) for (cin >> d; d--; ) cin >> v, ke[u].insert(v);
    cin >> q;
    while (q--) {
        int l, u, v;
        cin >> l >> u;
        if (l == 1) {
            cin >> v;
            if (ke[u].count(v)) ke[u].erase(v), ke[v].erase(u);
            else ke[u].insert(v), ke[v].insert(u);
        } else {
            kq = 0;
            duyet(u, 0);
            cout << kq << '\n';
        }
    }
}
