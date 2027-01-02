// Hệ thống mạng - cây chỉ số nhị phân, xử lí câu hỏi theo thứ tự, O((n + q) log n)
//
// Gọi viTri[x] là vị trí của x trong dãy b. Câu hỏi trở thành: trong các chỉ số i từ x tới y, có
// bao nhiêu i mà viTri[a[i]] nằm trong [u, v]?
//
// Kết quả là (số đếm với i <= y) - (số đếm với i <= x - 1). Đưa dần a[1], a[2], ... vào cây và
// trả lời các phần khi tới đúng chỉ số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1), viTri(n + 1);

    for (int i = 1; i <= n; i++) cin >> a[i];

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        viTri[x] = i;
    }

    struct Phan {
        int u, v, id, dau;
    };

    vector<vector<Phan>> theoChiSo(n + 1);

    for (int i = 0; i < q; i++) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;
        theoChiSo[y].push_back({u, v, i, 1});
        theoChiSo[x - 1].push_back({u, v, i, -1});
    }

    vector<int> cay(n + 1, 0), dapAn(q, 0);

    auto dem = [&](int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += cay[i];
        return s;
    };

    for (int i = 1; i <= n; i++) {
        for (int j = viTri[a[i]]; j <= n; j += j & -j) cay[j]++;

        for (const Phan &p : theoChiSo[i]) dapAn[p.id] += p.dau * (dem(p.v) - dem(p.u - 1));
    }

    for (int x : dapAn) cout << x << '\n';

    return 0;
}
