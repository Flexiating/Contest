// SAI: quên rằng chu trình có thể còn nguyên sau khi bỏ hai đỉnh.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, kq = 0;
    cin >> n;
    vector<pair<int, int>> e(n);
    vector<int> b(n + 1);
    for (auto &[u, v] : e) cin >> u >> v, b[u]++, b[v]++;
    for (auto [u, v] : e) kq += b[u] + b[v] - 3 >= 2;
    cout << kq << '\n';
}
