// Trại hè ven hồ - phân rã trọng tâm và cây Fenwick, O((N + Q) log^2 N)
//
// Dựng cây trọng tâm. Đường đi giữa hai nhà v và u đi qua một trọng tâm c là tổ tiên chung của chúng trong cây trọng tâm, khi đó
// khoảng cách bằng dist(v, c) + dist(c, u).
//
// Máy phát ở v bán kính d: với mỗi trọng tâm c đứng trên v (kể cả v), nếu r = d - dist(v, c) không âm thì mọi nhà trong phần của c
// cách c không quá r đều được phủ. Lưu tần số f tại vị trí r của c.
//
// Hỏi nhà u: với mỗi trọng tâm c đứng trên u, lấy tần số lớn nhất trong các vị trí r >= dist(u, c). Mỗi trọng tâm có một cây
// Fenwick lấy giá trị lớn nhất của phần đuôi. Nếu v và u cùng phía của c thì khoảng cách thật còn nhỏ hơn tổng hai đoạn, nên kết
// quả vẫn đúng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> ke(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    // tren[u]: các cặp (trọng tâm, khoảng cách tới trọng tâm đó).
    vector<vector<pair<int, int>>> tren(n + 1);
    vector<vector<int>> cay(n + 1);
    vector<bool> daBo(n + 1, false);
    vector<int> soNha(n + 1), cha(n + 1);

    // Duyệt phần chứa s, trả về các nhà theo thứ tự thăm.
    auto duyet = [&](int s) {
        vector<int> thuTu = {s};
        cha[s] = 0;
        for (size_t i = 0; i < thuTu.size(); i++) {
            int u = thuTu[i];
            for (int v : ke[u]) {
                if (daBo[v] || v == cha[u]) continue;
                cha[v] = u;
                thuTu.push_back(v);
            }
        }
        return thuTu;
    };

    vector<int> choXuLi = {1};
    while (!choXuLi.empty()) {
        int s = choXuLi.back();
        choXuLi.pop_back();

        vector<int> phan = duyet(s);
        int tong = phan.size(), trongTam = s;

        for (int i = tong - 1; i >= 0; i--) {
            int u = phan[i], lonNhat = 0;
            soNha[u] = 1;
            for (int v : ke[u]) {
                if (daBo[v] || v == cha[u]) continue;
                soNha[u] += soNha[v];
                lonNhat = max(lonNhat, soNha[v]);
            }
            if (max(lonNhat, tong - soNha[u]) * 2 <= tong) trongTam = u;
        }

        phan = duyet(trongTam);
        int xaNhat = 0;
        for (int u : phan) {
            int d = u == trongTam ? 0 : tren[cha[u]].back().second + 1;
            tren[u].push_back({trongTam, d});
            xaNhat = max(xaNhat, d);
        }
        cay[trongTam].assign(xaNhat + 2, -1);

        daBo[trongTam] = true;
        for (int v : ke[trongTam]) if (!daBo[v]) choXuLi.push_back(v);
    }

    int q;
    cin >> q;
    while (q--) {
        int loai, v;
        cin >> loai >> v;

        if (loai == 1) {
            int f, d;
            cin >> f >> d;

            for (auto [c, kc] : tren[v]) {
                if (d < kc) continue;

                int r = min(d - kc, (int)cay[c].size() - 2);
                for (int i = r + 1; i > 0; i -= i & -i) cay[c][i] = max(cay[c][i], f);
            }
        } else {
            int ketQua = -1;
            for (auto [c, kc] : tren[v]) {
                for (int i = kc + 1; i < (int)cay[c].size(); i += i & -i) ketQua = max(ketQua, cay[c][i]);
            }
            cout << ketQua << '\n';
        }
    }

    return 0;
}
