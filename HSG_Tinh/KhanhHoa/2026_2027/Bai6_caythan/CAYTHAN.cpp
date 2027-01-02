// Cây thần cổ đại - phân rã trọng tâm, O((N log N + Q) * 25)
//
// Gọi lệch là số lần chọn đỏ trừ số lần chọn xanh. Lệch luôn nằm trong [-2, 2], nên một đoạn
// đường được mô tả bằng bảng 5 x 5: tổng lớn nhất khi vào với độ lệch s và ra với độ lệch t.
//
// Với trọng tâm c, chia đường đi u -> v thành hai phần:
//   - u -> c, tính cả c: vao[u][s][t], thêm đỉnh vào đầu đường khi đi ra xa c;
//   - c -> v, không tính c: ra[v][s][t], thêm đỉnh vào cuối đường khi đi ra xa c.
// Kết quả là max theo s của vao[u][0][s] + max theo t của ra[v][s][t].
//
// Mỗi câu hỏi được trả lời ở trọng tâm đầu tiên tách u và v ra (hoặc trùng với u hay v).

#include <bits/stdc++.h>
using namespace std;

const long long AM_VO_CUNG = -4000000000000000000LL / 4;

typedef array<array<long long, 5>, 5> Bang;    // chỉ số 0 .. 4 ứng với độ lệch -2 .. 2

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> doMau(n + 1), xanh(n + 1);
    for (int i = 1; i <= n; i++) cin >> doMau[i];
    for (int i = 1; i <= n; i++) cin >> xanh[i];

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> dau(q), cuoi(q);
    vector<int> tatCa(q);

    for (int i = 0; i < q; i++) {
        cin >> dau[i] >> cuoi[i];
        tatCa[i] = i;
    }

    vector<bool> daXoa(n + 1, false);
    vector<int> cha(n + 1), co(n + 1), nhanh(n + 1);
    vector<Bang> vao(n + 1), ra(n + 1);
    vector<long long> dapAn(q);

    auto duyet = [&](int goc) {
        vector<int> ds = {goc};
        cha[goc] = 0;

        for (size_t i = 0; i < ds.size(); i++) {
            for (int v : ke[ds[i]]) {
                if (v == cha[ds[i]] || daXoa[v]) continue;
                cha[v] = ds[i];
                ds.push_back(v);
            }
        }

        return ds;
    };

    // Thêm đỉnh u vào đầu đường: chọn màu cho u rồi đi tiếp theo bảng cu.
    auto themDau = [&](int u, const Bang &cu) {
        Bang moi;

        for (int s = 0; s < 5; s++) {
            for (int t = 0; t < 5; t++) {
                long long x = AM_VO_CUNG;
                if (s < 4) x = max(x, doMau[u] + cu[s + 1][t]);
                if (s > 0) x = max(x, xanh[u] + cu[s - 1][t]);
                moi[s][t] = x;
            }
        }

        return moi;
    };

    // Thêm đỉnh u vào cuối đường.
    auto themCuoi = [&](int u, const Bang &cu) {
        Bang moi;

        for (int s = 0; s < 5; s++) {
            for (int t = 0; t < 5; t++) {
                long long x = AM_VO_CUNG;
                if (t > 0) x = max(x, doMau[u] + cu[s][t - 1]);
                if (t < 4) x = max(x, xanh[u] + cu[s][t + 1]);
                moi[s][t] = x;
            }
        }

        return moi;
    };

    Bang donVi;
    for (int s = 0; s < 5; s++)
        for (int t = 0; t < 5; t++) donVi[s][t] = s == t ? 0 : AM_VO_CUNG;

    vector<pair<int, vector<int>>> nganXep;    // (một đỉnh của vùng, các câu hỏi trong vùng)
    nganXep.push_back({1, tatCa});

    while (!nganXep.empty()) {
        auto [goc, cauHoi] = move(nganXep.back());
        nganXep.pop_back();

        if (cauHoi.empty()) continue;

        // Tìm trọng tâm.
        vector<int> ds = duyet(goc);
        int c = goc;

        for (int i = (int)ds.size() - 1; i >= 0; i--) {
            int u = ds[i];
            co[u] = 1;

            for (int v : ke[u])
                if (v != cha[u] && !daXoa[v]) co[u] += co[v];

            if (co[u] * 2 >= (int)ds.size()) {
                c = u;
                break;
            }
        }

        // Tính các bảng từ trọng tâm đi ra.
        ds = duyet(c);
        nhanh[c] = c;
        vao[c] = themDau(c, donVi);
        ra[c] = donVi;

        for (size_t i = 1; i < ds.size(); i++) {
            int u = ds[i], p = cha[u];
            nhanh[u] = p == c ? u : nhanh[p];
            vao[u] = themDau(u, vao[p]);
            ra[u] = themCuoi(u, ra[p]);
        }

        unordered_map<int, vector<int>> conLai;

        for (int i : cauHoi) {
            int u = dau[i], v = cuoi[i];

            if (nhanh[u] == nhanh[v] && u != c) {
                conLai[nhanh[u]].push_back(i);
                continue;
            }

            long long tot = AM_VO_CUNG;

            for (int s = 0; s < 5; s++)
                for (int t = 0; t < 5; t++) tot = max(tot, vao[u][2][s] + ra[v][s][t]);

            dapAn[i] = tot;
        }

        daXoa[c] = true;
        for (auto &[v, cau] : conLai) nganXep.push_back({v, move(cau)});
    }

    for (long long x : dapAn) cout << x << '\n';

    return 0;
}
