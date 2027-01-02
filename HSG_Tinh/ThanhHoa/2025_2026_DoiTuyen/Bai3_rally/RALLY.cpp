// Đường đua - nhảy tới tổ tiên gần nhất có chữ cái cho trước, O(26 N + tổng |A|)
//
// Gọi z là tổ tiên chung gần nhất của u và v. Đường đi gồm phần đi lên u..z và phần đi xuống tới v.
//
//   - Từ u đi lên tới z, tham lam ghép được nhiều nhất x kí tự đầu của A.
//   - Từ v đi lên, không tính z, tham lam ghép được nhiều nhất y kí tự cuối của A.
//
// A là dãy con khi và chỉ khi x + y >= |A|.
//
// Để ghép nhanh, với mỗi đỉnh lưu gan[đỉnh][c] là tổ tiên gần nhất (kể cả chính nó) có chữ c.
// Bảng này chép từ đỉnh cha rồi sửa một ô.

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 150005;

int gan[MAXN][26];
int cha[MAXN], doSau[MAXN], coCon[MAXN], conLon[MAXN], dauChuoi[MAXN];
vector<int> ke[MAXN];

int toTienChung(int u, int v) {
    while (dauChuoi[u] != dauChuoi[v]) {
        if (doSau[dauChuoi[u]] < doSau[dauChuoi[v]]) swap(u, v);
        u = cha[dauChuoi[u]];
    }

    return doSau[u] < doSau[v] ? u : v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string chu;
    cin >> n >> q >> chu;

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    // Đỉnh 0 là đỉnh ảo nằm trên gốc, có độ sâu 0
    vector<int> thuTu = {1};
    doSau[1] = 1;

    for (size_t i = 0; i < thuTu.size(); i++) {
        int u = thuTu[i];

        memcpy(gan[u], gan[cha[u]], sizeof(gan[u]));
        gan[u][chu[u - 1] - 'a'] = u;

        for (int v : ke[u]) {
            if (v == cha[u]) continue;

            cha[v] = u;
            doSau[v] = doSau[u] + 1;
            thuTu.push_back(v);
        }
    }

    // Phân rã nặng nhẹ để tìm tổ tiên chung
    for (int i = n - 1; i >= 0; i--) {
        int u = thuTu[i];
        coCon[u]++;
        coCon[cha[u]] += coCon[u];
        if (coCon[u] > coCon[conLon[cha[u]]] || conLon[cha[u]] == 0) conLon[cha[u]] = u;
    }

    for (int u : thuTu) {
        dauChuoi[u] = u != 1 && conLon[cha[u]] == u ? dauChuoi[cha[u]] : u;
    }

    while (q--) {
        int u, v;
        string a;
        cin >> u >> v >> a;

        int z = toTienChung(u, v);
        int doDai = a.size();
        int dau = 0, cuoi = 0;

        for (int x = u; dau < doDai; dau++) {
            x = gan[x][a[dau] - 'a'];
            if (doSau[x] < doSau[z]) break;
            x = cha[x];
        }

        for (int x = v; cuoi < doDai; cuoi++) {
            x = gan[x][a[doDai - 1 - cuoi] - 'a'];
            if (doSau[x] <= doSau[z]) break;
            x = cha[x];
        }

        cout << (dau + cuoi >= doDai ? "YES" : "NO") << '\n';
    }

    return 0;
}
