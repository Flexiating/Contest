// SAI: không đánh dấu nút có hậu tố là xâu cấm, ví dụ cấm "1" và "0110".

#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 111'539'786;

    int n, k;
    cin >> n >> k;

    vector<array<int, 2>> con(1, {0, 0});
    vector<int> lienKet(1, 0), cam(1, 0);

    while (k--) {
        string mau;
        cin >> mau;

        int u = 0;
        for (char c : mau) {
            if (con[u][c - '0'] == 0) {
                con[u][c - '0'] = con.size();
                con.push_back({0, 0});
                lienKet.push_back(0);
                cam.push_back(0);
            }
            u = con[u][c - '0'];
        }
        cam[u] = 1;
    }

    queue<int> h;
    for (int v : con[0]) if (v) h.push(v);

    while (!h.empty()) {
        int u = h.front();
        h.pop();

        for (int c = 0; c < 2; c++) {
            int v = con[u][c];
            if (v == 0) con[u][c] = con[lienKet[u]][c];
            else lienKet[v] = con[lienKet[u]][c], h.push(v);
        }
    }

    vector<int> f(con.size(), 0);
    f[0] = 1;

    while (n--) {
        vector<int> g(con.size(), 0);
        for (size_t u = 0; u < con.size(); u++) {
            for (int v : con[u]) if (!cam[v]) g[v] = (g[v] + f[u]) % MOD;
        }
        f = g;
    }

    cout << accumulate(f.begin(), f.end(), 0LL) % MOD << endl;

    return 0;
}
