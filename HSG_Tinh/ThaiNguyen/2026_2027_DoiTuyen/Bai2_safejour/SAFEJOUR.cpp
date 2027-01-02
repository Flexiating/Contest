// Hành trình an toàn - chặt nhị phân và đường đi dài nhất, O((N + M) log M)
//
// Với một mức nguy hiểm X, chỉ dùng các lối đi có mức không quá X. Có hành trình đúng K lối đi bắt đầu từ địa điểm 1 khi và chỉ
// khi đường đi dài nhất từ 1 có ít nhất K lối đi, vì có thể dừng lại sớm.
//
// Đồ thị không có chu trình nên sắp thứ tự tô pô một lần, mỗi X tính đường đi dài nhất trong O(N + M). X càng lớn càng dễ, nên
// chặt nhị phân trên các mức nguy hiểm đã sắp xếp.

#include <bits/stdc++.h>
using namespace std;

struct LoiDi {
    int u, v, d;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<LoiDi> loi(m);
    vector<int> bacVao(n + 1, 0);
    vector<vector<int>> ke(n + 1);
    for (LoiDi &l : loi) {
        cin >> l.u >> l.v >> l.d;
        ke[l.u].push_back(l.v);
        bacVao[l.v]++;
    }

    vector<int> thuTu, viTri(n + 1);
    for (int u = 1; u <= n; u++) if (bacVao[u] == 0) thuTu.push_back(u);
    for (int i = 0; i < (int)thuTu.size(); i++) {
        viTri[thuTu[i]] = i;
        for (int v : ke[thuTu[i]]) if (--bacVao[v] == 0) thuTu.push_back(v);
    }

    // Xếp các lối đi theo thứ tự tô pô của điểm đầu.
    sort(loi.begin(), loi.end(), [&](const LoiDi &a, const LoiDi &b) { return viTri[a.u] < viTri[b.u]; });

    auto diDuoc = [&](int mucNguyHiem) {
        vector<int> dai(n + 1, -1);
        dai[1] = 0;

        for (const LoiDi &l : loi) {
            if (l.d > mucNguyHiem || dai[l.u] < 0) continue;

            dai[l.v] = max(dai[l.v], dai[l.u] + 1);
            if (dai[l.v] >= k) return true;
        }

        return false;
    };

    vector<int> muc(m);
    for (int i = 0; i < m; i++) muc[i] = loi[i].d;
    sort(muc.begin(), muc.end());

    if (!diDuoc(muc.back())) {
        cout << -1 << '\n';
        return 0;
    }

    int thap = 0, cao = m - 1;
    while (thap < cao) {
        int giua = (thap + cao) / 2;

        if (diDuoc(muc[giua])) cao = giua;
        else thap = giua + 1;
    }

    cout << muc[thap] << '\n';

    return 0;
}
