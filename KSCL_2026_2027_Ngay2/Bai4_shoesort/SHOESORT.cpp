// SHOESORT - Sap xep giay. O(N log N).
// Voi moi co, ghep chiec trai thu k voi chiec phai thu k (theo thu tu xuat hien).
// Cac doi xep theo vi tri chiec dung truoc; trong doi, trai truoc phai sau.
// Gan vi tri dich cho moi chiec, dap an = so nghich the cua day vi tri dich (Fenwick).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int L = 2 * n;
    vector<int> a(L);
    for (auto &x : a) scanf("%d", &x);
    vector<vector<int>> lef(n + 1), rig(n + 1);
    for (int i = 0; i < L; i++) (a[i] < 0 ? lef : rig)[abs(a[i])].push_back(i);
    vector<int> partner(L);
    for (int s = 1; s <= n; s++)
        for (size_t k = 0; k < lef[s].size(); k++) { int l = lef[s][k], r = rig[s][k]; partner[l] = r; partner[r] = l; }
    vector<int> tgt(L);
    int c = 0;
    for (int i = 0; i < L; i++) {
        int j = partner[i];
        if (j < i) continue;
        int l = a[i] < 0 ? i : j, r = a[i] < 0 ? j : i;
        tgt[l] = c; tgt[r] = c + 1; c += 2;
    }
    vector<int> bit(L + 1, 0);
    long long inv = 0;
    for (int i = L - 1; i >= 0; i--) {
        for (int x = tgt[i]; x > 0; x -= x & -x) inv += bit[x];       // so phan tu ben phai co dich nho hon
        for (int x = tgt[i] + 1; x <= L; x += x & -x) bit[x]++;
    }
    printf("%lld\n", inv);
}
