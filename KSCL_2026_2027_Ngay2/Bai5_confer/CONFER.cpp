// CONFER - Hoi nghi. O(n log n) moi bo du lieu.
// Tham lam theo dau mut phai cho m doan doi mot khong giao nhau g_1..g_m voi cac diem p_k = r(g_k);
// moi doan chua it nhat mot diem p_k. Gan moi doan cho diem dau tien no chua.
// Nhom 1: doan gan voi p_1..p_{m/2}; nhom 2: phan con lai. Mot nhom co >= n/2 doan.
// Lay nhom do: m/2 doan g cua nhom (doi mot khong giao) + doan bat ky cua nhom cho du n/2.
// Moi doan duoc chon chua mot trong m/2 diem cua nhom nen tap tuong thich lon nhat dung bang m/2.
#include <bits/stdc++.h>
using namespace std;

static char buf[1 << 25];
int bl = 0, bp = 0;
static inline int gc() { if (bp == bl) { bl = fread(buf, 1, sizeof buf, stdin); bp = 0; if (bl <= 0) return -1; } return buf[bp++]; }
static inline long long rd() { int c = gc(); while (c != '-' && (c < '0' || c > '9')) c = gc(); long long x = 0; while (c >= '0' && c <= '9') { x = x * 10 + c - '0'; c = gc(); } return x; }

int main() {
    int t = rd();
    string out;
    while (t--) {
        int n = rd();
        vector<long long> l(n), r(n);
        for (int i = 0; i < n; i++) { l[i] = rd(); r[i] = rd(); }
        vector<int> ord(n);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return r[a] < r[b]; });
        vector<long long> pts; vector<int> g;
        long long last = LLONG_MIN;
        for (int i : ord) if (l[i] > last) { last = r[i]; pts.push_back(r[i]); g.push_back(i); }
        int m = pts.size(), half = m / 2;
        vector<int> grp(n);
        int cnt0 = 0;
        for (int i = 0; i < n; i++) {
            int k = lower_bound(pts.begin(), pts.end(), l[i]) - pts.begin();   // diem dau tien trong doan
            grp[i] = k < half ? 0 : 1;
            cnt0 += grp[i] == 0;
        }
        int G = cnt0 >= n / 2 ? 0 : 1;
        vector<char> used(n, 0);
        vector<int> pick;
        for (int k = G ? half : 0; k < (G ? m : half); k++) { pick.push_back(g[k]); used[g[k]] = 1; }
        for (int i = 0; i < n && (int)pick.size() < n / 2; i++) if (!used[i] && grp[i] == G) pick.push_back(i);
        for (size_t k = 0; k < pick.size(); k++) { if (k) out += ' '; out += to_string(pick[k] + 1); }
        out += '\n';
    }
    fputs(out.c_str(), stdout);
}
