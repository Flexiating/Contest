// Lời giải trâu: quy hoạch động theo bộ nhu cầu còn lại của mọi thành phố.

#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> ke;
vector<vector<int>> duong;
map<vector<int>, int> nho;

int giai(const vector<int> &p) {
    int dau = 0;
    while (dau < n && p[dau] == 0) dau++;

    if (dau == n) return 0;

    auto it = nho.find(p);
    if (it != nho.end()) return it->second;

    int totNhat = INT_MAX;

    // Phải có một chuyến đi qua thành phố dau.
    for (const vector<int> &d : duong) {
        if (!count(d.begin(), d.end(), dau)) continue;

        vector<int> moi = p;
        for (int v : d) moi[v] = max(0, moi[v] - 1);

        totNhat = min(totNhat, giai(moi) + 1);
    }

    return nho[p] = totNhat;
}

int main() {
    cin >> n;

    vector<int> p(n);
    for (int &x : p) cin >> x;

    ke.resize(n);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u - 1].push_back(v - 1);
        ke[v - 1].push_back(u - 1);
    }

    vector<int> tren;

    function<void(int, int, int)> di = [&](int goc, int u, int cha) {
        tren.push_back(u);
        if (goc <= u) duong.push_back(tren);

        for (int v : ke[u])
            if (v != cha) di(goc, v, u);

        tren.pop_back();
    };

    for (int goc = 0; goc < n; goc++) di(goc, goc, -1);

    cout << giai(p) << endl;

    return 0;
}
