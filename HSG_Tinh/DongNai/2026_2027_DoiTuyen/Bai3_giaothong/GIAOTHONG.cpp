// Mạng lưới giao thông - O(N)
//
// Đồ thị liên thông có N đỉnh, N cạnh nên có đúng một chu trình. Khi bỏ hai đầu
// u, v của một cạnh:
//     số đỉnh còn lại:  N - 2
//     số cạnh còn lại:  N - (bac[u] + bac[v] - 1)
// Trong phần còn lại, số thành phần = số đỉnh - số cạnh + số chu trình
//     = bac[u] + bac[v] - 3 + (1 nếu chu trình không chứa u lẫn v).
// Cạnh là trọng yếu khi số thành phần từ 2 trở lên.
//
// Tìm các đỉnh trên chu trình bằng cách bỏ dần các đỉnh bậc 1.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> canh(n);
    vector<vector<int>> ke(n + 1);

    for (auto &[u, v] : canh) {
        cin >> u >> v;

        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> bacCon(n + 1);
    vector<bool> trenChuTrinh(n + 1, true);
    queue<int> la;

    for (int u = 1; u <= n; u++) {
        bacCon[u] = ke[u].size();
        if (bacCon[u] == 1) la.push(u);
    }

    while (!la.empty()) {
        int u = la.front();
        la.pop();
        trenChuTrinh[u] = false;

        for (int v : ke[u]) {
            if (--bacCon[v] == 1) la.push(v);
        }
    }

    int dapAn = 0;

    for (auto [u, v] : canh) {
        int conChuTrinh = (!trenChuTrinh[u] && !trenChuTrinh[v]) ? 1 : 0;
        int soThanhPhan = (int) ke[u].size() + (int) ke[v].size() - 3 + conChuTrinh;

        if (soThanhPhan >= 2) dapAn++;
    }

    cout << dapAn << '\n';

    return 0;
}
