// CONFER - cac loi giai SAI de kiem tra test (tham so mode):
// 1 = lay n/2 su kien co dau mut phai nho nhat; 2 = luon lay nhom 1 (m/2 diem dau), thieu thi lay them bat ky;
// 3 = coi hai doan cham dau mut la khong giao nhau (doan nua mo); 4 = m/2 doan tham lam dau + cac chi so nho nhat.
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char **argv) {
    int mode = atoi(argv[1]); int t; scanf("%d", &t); string out;
    while (t--) {
        int n; scanf("%d", &n); vector<long long> l(n), r(n);
        for (int i = 0; i < n; i++) scanf("%lld %lld", &l[i], &r[i]);
        vector<int> ord(n); iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return r[a] < r[b]; });
        vector<int> pick;
        if (mode == 1) pick.assign(ord.begin(), ord.begin() + n / 2);
        else {
            vector<long long> pts; vector<int> g; long long last = LLONG_MIN;
            for (int i : ord) if (mode == 3 ? l[i] >= last : l[i] > last) { last = r[i]; pts.push_back(r[i]); g.push_back(i); }
            int m = pts.size(), half = m / 2; vector<char> used(n, 0);
            for (int k = 0; k < half; k++) { pick.push_back(g[k]); used[g[k]] = 1; }
            vector<int> grp(n);
            for (int i = 0; i < n; i++) grp[i] = (lower_bound(pts.begin(), pts.end(), l[i]) - pts.begin()) < half ? 0 : 1;
            if (mode == 2 || mode == 3) for (int i = 0; i < n && (int)pick.size() < n / 2; i++) if (!used[i] && grp[i] == 0) { pick.push_back(i); used[i] = 1; }
            for (int i = 0; i < n && (int)pick.size() < n / 2; i++) if (!used[i]) { pick.push_back(i); used[i] = 1; }
        }
        for (size_t k = 0; k < pick.size(); k++) { if (k) out += ' '; out += to_string(pick[k] + 1); }
        out += '\n';
    }
    fputs(out.c_str(), stdout);
}
