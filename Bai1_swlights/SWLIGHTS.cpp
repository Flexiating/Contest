// SWLIGHTS - Bat tat den. O(n + m) moi bo du lieu.
//
// Goi U la cac toa nha phai bat (d = 1), Z la cac toa phai tat (d = 0).
// * Hanh lang hai dau cung trang thai cuoi: den hanh lang cuoi cung bang trang thai do, nen can c = d.
// * Hanh lang u - z (u thuoc U, z thuoc Z): goi G_u la lan cuoi u chuyen tat -> bat,
//   F_z la lan cuoi z chuyen bat -> tat (khong co thi coi la -vo cung). Den hanh lang cuoi cung
//   bang 1 khi va chi khi G_u < F_z:
//     G_u < F_z: ngay truoc F_z ca hai dang bat (den = 1), sau do u bat, z tat mai -> giu 1.
//     F_z < G_u: ngay truoc G_u ca hai dang tat (den = 0), sau do lech nhau mai -> giu 0.
// Vay moi hanh lang lech cho mot rang buoc thu tu: c = 1 -> G_u truoc F_z, c = 0 -> F_z truoc G_u.
// Co dap an khi va chi khi do thi rang buoc khong co chu trinh. Lam theo thu tu topo:
// su kien G_u: "bat u"; su kien F_z: "bat z, tat z" (chi can neu co hanh lang c = 1 noi vao z).
#include <bits/stdc++.h>
using namespace std;

static char buf[1 << 25];
int bufLen = 0;
static inline int readInt() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) c = getchar();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}

int main() {
    int t = readInt();
    string out;
    out.reserve(1 << 22);
    while (t--) {
        int n = readInt(), m = readInt();
        vector<int> a(m), b(m), c(m);
        for (int i = 0; i < m; i++) { a[i] = readInt(); b[i] = readInt(); c[i] = readInt(); }
        vector<int> d(n + 1);
        for (int i = 1; i <= n; i++) d[i] = readInt();

        bool ok = true;
        vector<int> head(n + 1, -1), nxt, to, indeg(n + 1, 0);
        vector<char> needOn(n + 1, 0);
        for (int i = 0; i < m; i++) {
            int x = a[i], y = b[i];
            if (d[x] == d[y]) { if (c[i] != d[x]) ok = false; continue; }
            int u = d[x] == 1 ? x : y, z = d[x] == 1 ? y : x;
            int from = c[i] == 1 ? u : z, dest = c[i] == 1 ? z : u;
            if (c[i] == 1) needOn[z] = 1;
            to.push_back(dest); nxt.push_back(head[from]); head[from] = (int)to.size() - 1;
            indeg[dest]++;
        }
        vector<int> order;
        if (ok) {
            order.reserve(n);
            for (int v = 1; v <= n; v++) if (!indeg[v]) order.push_back(v);
            for (size_t i = 0; i < order.size(); i++)
                for (int e = head[order[i]]; e != -1; e = nxt[e])
                    if (--indeg[to[e]] == 0) order.push_back(to[e]);
            if ((int)order.size() < n) ok = false;
        }
        if (!ok) { out += "NO\n"; continue; }
        string ops;
        int s = 0;
        for (int v : order) {
            if (d[v] == 1) { ops += to_string(v) + " 1\n"; s++; }
            else if (needOn[v]) { ops += to_string(v) + " 1\n" + to_string(v) + " 0\n"; s += 2; }
        }
        out += "YES\n" + to_string(s) + "\n" + ops;
    }
    fwrite(out.data(), 1, out.size(), stdout);
}
