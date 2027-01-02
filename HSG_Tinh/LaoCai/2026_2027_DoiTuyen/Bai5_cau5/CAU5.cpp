// Cây con gốc v - cây phân đoạn bền vững trên thứ tự Euler, O((n + Q) log n)
//
// Duyệt cây để mỗi cây con thành một đoạn liên tiếp. Phiên bản thứ i của cây phân đoạn đếm các giá trị (đã nén) trong i đỉnh đầu
// tiên. Hiệu của hai phiên bản cho biết số lượng trong một đoạn, từ đó đi xuống để tìm giá trị nhỏ thứ k.

#include <bits/stdc++.h>
using namespace std;

struct Nut {
    int trai = 0, phai = 0, dem = 0;
};

vector<Nut> nut(1);

int them(int cu, int l, int r, int viTri) {
    int moi = nut.size();
    nut.push_back(nut[cu]);
    nut[moi].dem++;
    if (l == r) return moi;

    int giua = (l + r) / 2;
    if (viTri <= giua) {
        int con = them(nut[cu].trai, l, giua, viTri);
        nut[moi].trai = con;
    } else {
        int con = them(nut[cu].phai, giua + 1, r, viTri);
        nut[moi].phai = con;
    }
    return moi;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> w(n + 1), cha(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> w[i];

    vector<vector<int>> con(n + 1);
    for (int i = 2; i <= n; i++) {
        cin >> cha[i];
        con[cha[i]].push_back(i);
    }

    vector<int> b(w.begin() + 1, w.end());
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    int m = b.size();

    vector<int> vao(n + 1), soDinh(n + 1, 1), thuTu, nganXep = {1}, phienBan = {0};
    while (!nganXep.empty()) {
        int u = nganXep.back();
        nganXep.pop_back();

        vao[u] = thuTu.size();
        thuTu.push_back(u);

        int hang = lower_bound(b.begin(), b.end(), w[u]) - b.begin();
        phienBan.push_back(them(phienBan.back(), 0, m - 1, hang));
        for (int v : con[u]) nganXep.push_back(v);
    }
    for (int i = n - 1; i > 0; i--) soDinh[cha[thuTu[i]]] += soDinh[thuTu[i]];

    int q;
    cin >> q;
    while (q--) {
        int v, k;
        cin >> v >> k;

        if (k > soDinh[v]) {
            cout << -1 << '\n';
            continue;
        }

        int truoc = phienBan[vao[v]], sau = phienBan[vao[v] + soDinh[v]];
        int l = 0, r = m - 1;
        while (l < r) {
            int giua = (l + r) / 2;
            int benTrai = nut[nut[sau].trai].dem - nut[nut[truoc].trai].dem;

            if (k <= benTrai) {
                truoc = nut[truoc].trai;
                sau = nut[sau].trai;
                r = giua;
            } else {
                k -= benTrai;
                truoc = nut[truoc].phai;
                sau = nut[sau].phai;
                l = giua + 1;
            }
        }
        cout << b[l] << '\n';
    }

    return 0;
}
