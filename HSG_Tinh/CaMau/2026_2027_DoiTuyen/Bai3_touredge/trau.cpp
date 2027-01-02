// Đảo chiều cạnh - lời giải trâu O(N^4): đảo từng cung rồi tìm đỉnh đi được tới mọi đỉnh.

#include <bits/stdc++.h>
using namespace std;

int n, p;
vector<string> a;

int demTot() {
    int tot = 0;

    for (int s = 0; s < n; s++) {
        vector<int> x(n, 0), q = {s};
        x[s] = 1;
        for (size_t i = 0; i < q.size(); i++)
            for (int v = 0; v < n; v++) if (a[q[i]][v] == '+' && !x[v]) x[v] = 1, q.push_back(v);
        tot += (int) q.size() == n;
    }

    return tot;
}

int main() {
    cin >> n >> p;
    a.resize(n);
    for (auto &s : a) cin >> s;

    int k = demTot();
    vector<int> c(n + 1, 0);

    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++) if (a[u][v] == '+') {
            a[u][v] = '-', a[v][u] = '+';
            c[demTot()]++;
            a[u][v] = '+', a[v][u] = '-';
        }

    cout << k << '\n';
    for (int i = p ? 1 : k + 1; i <= n; i++) cout << c[i] << ' ';
    cout << '\n';
}
