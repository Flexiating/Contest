// Trạm cứu hộ - cây ảo, O((n + tổng k) log n)
//
// Xét một lối đi chia cây thành hai phía, một phía có t đội và phía kia có k - t đội. Dù tập trung ở đâu thì ít nhất min(t, k - t)
// đội phải đi qua lối này, và tập trung ở trọng tâm của tập các đội thì mọi lối đều đạt đúng mức đó. Vậy kết quả là tổng của
// w * min(t, k - t) trên mọi lối đi.
//
// Với mỗi tình huống, chỉ cần xét cây ảo: các trạm có đội và tổ tiên chung gần nhất của hai trạm liền nhau theo thứ tự thăm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});
    }

    // Thứ tự thăm trước. bang[0][i] là cha của đỉnh có thứ tự i, dùng để hỏi tổ tiên chung bằng bảng thưa.
    vector<int> thuTu(n + 1, 0), dinh(n + 1), cha(n + 1, 0);
    vector<long long> xa(n + 1, 0);
    vector<int> nganXep = {1};
    int dem = 0;
    while (!nganXep.empty()) {
        int u = nganXep.back();
        nganXep.pop_back();
        thuTu[u] = ++dem;
        dinh[dem] = u;

        for (auto [v, w] : ke[u]) {
            if (v == cha[u]) continue;
            cha[v] = u;
            xa[v] = xa[u] + w;
            nganXep.push_back(v);
        }
    }

    int soMuc = 1;
    while ((1 << soMuc) <= n) soMuc++;

    vector<vector<int>> bang(soMuc, vector<int>(n + 1, 0));   // lưu thứ tự thăm của cha
    for (int i = 1; i <= n; i++) bang[0][i] = thuTu[cha[dinh[i]]];
    for (int b = 1; b < soMuc; b++) {
        for (int i = 1; i + (1 << b) <= n + 1; i++) bang[b][i] = min(bang[b - 1][i], bang[b - 1][i + (1 << (b - 1))]);
    }

    // Tổ tiên chung của hai đỉnh có thứ tự i <= j, trả về thứ tự thăm.
    auto toTienChung = [&](int i, int j) {
        if (i == j) return i;
        int b = __lg(j - i);
        return min(bang[b][i + 1], bang[b][j - (1 << b) + 1]);
    };

    vector<int> soDoi(n + 1, 0);
    while (q--) {
        int k;
        cin >> k;

        vector<int> nut(k);   // các đỉnh được viết theo thứ tự thăm
        for (int &x : nut) {
            cin >> x;
            x = thuTu[x];
        }
        sort(nut.begin(), nut.end());
        for (int x : nut) soDoi[x] = 1;

        for (int i = 0; i + 1 < k; i++) nut.push_back(toTienChung(nut[i], nut[i + 1]));
        sort(nut.begin(), nut.end());
        nut.erase(unique(nut.begin(), nut.end()), nut.end());

        long long ketQua = 0;
        for (int i = (int)nut.size() - 1; i > 0; i--) {
            int c = toTienChung(nut[i - 1], nut[i]);
            long long t = soDoi[nut[i]];

            ketQua += (xa[dinh[nut[i]]] - xa[dinh[c]]) * min(t, k - t);
            soDoi[c] += t;
        }
        for (int x : nut) soDoi[x] = 0;

        cout << ketQua << '\n';
    }

    return 0;
}
