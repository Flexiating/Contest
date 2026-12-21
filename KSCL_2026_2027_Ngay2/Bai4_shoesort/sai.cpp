// SHOESORT - cac loi giai SAI de kiem tra test (chon bang tham so): 1 = dem bang int (tran so),
// 2 = quen cong 1 khi chiec phai dung truoc chiec trai cua cung doi.
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char **argv) {
    int mode = atoi(argv[1]); int n; scanf("%d", &n); int L = 2 * n; vector<int> a(L); for (auto &x : a) scanf("%d", &x);
    vector<vector<int>> lef(n + 1), rig(n + 1);
    for (int i = 0; i < L; i++) (a[i] < 0 ? lef : rig)[abs(a[i])].push_back(i);
    vector<int> partner(L);
    for (int s = 1; s <= n; s++) for (size_t k = 0; k < lef[s].size(); k++) { partner[lef[s][k]] = rig[s][k]; partner[rig[s][k]] = lef[s][k]; }
    vector<int> tgt(L); int c = 0; int fix = 0;
    for (int i = 0; i < L; i++) { int j = partner[i]; if (j < i) continue; tgt[i] = c; tgt[j] = c + 1; if (a[i] > 0) fix++; c += 2; }
    vector<int> bit(L + 1, 0); long long inv = 0; int inv32 = 0;
    for (int i = L - 1; i >= 0; i--) { for (int x = tgt[i]; x > 0; x -= x & -x) { inv += bit[x]; inv32 += bit[x]; } for (int x = tgt[i] + 1; x <= L; x += x & -x) bit[x]++; }
    // tgt o day dat chiec dung truoc vao vi tri chan; dap an dung = inv + fix.
    if (mode == 1) printf("%d\n", inv32 + fix); else printf("%lld\n", inv);
}
