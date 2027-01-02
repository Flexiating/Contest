// Sửa chữa mạng - cây khung nhỏ nhất và cây Steiner, O(3^k * n + 2^k * m log n)
//
// Dự án loại 1 với k = n: cây khung nhỏ nhất của cả mạng.
//
// Dự án loại 1 với k <= 10: cây Steiner. f[S][u] là chi phí nhỏ nhất của một cây chứa u và các trạm chính trong tập S. Hoặc
// ghép hai cây cùng chứa u, hoặc kéo dài cây bằng đường đi ngắn nhất (Dijkstra).
//
// Dự án loại 2: cần nối mọi trạm không chính, có thể đi nhờ qua một số trạm chính. Thử mọi tập trạm chính đi nhờ (2^k tập),
// mỗi tập tìm cây khung nhỏ nhất của các trạm được dùng.

#include <bits/stdc++.h>
using namespace std;

const int VO_CUNG = 1000000000;

struct Canh {
    int u, v, w;
};

int n, k, m, loai;
vector<int> tram;
vector<Canh> canh;   // đã xếp tăng dần theo chi phí

int goc(vector<int> &cha, int u) {
    while (cha[u] != u) u = cha[u] = cha[cha[u]];
    return u;
}

// Cây khung nhỏ nhất của các trạm được dùng, VO_CUNG nếu không liên thông.
int cayKhung(const vector<bool> &dung) {
    vector<int> cha(n + 1);
    iota(cha.begin(), cha.end(), 0);

    int canNoi = count(dung.begin(), dung.end(), true) - 1;
    int tong = 0;

    for (const Canh &c : canh) {
        if (!dung[c.u] || !dung[c.v]) continue;

        int a = goc(cha, c.u), b = goc(cha, c.v);
        if (a == b) continue;

        cha[a] = b;
        tong += c.w;
        if (--canNoi == 0) break;
    }

    return canNoi == 0 ? tong : VO_CUNG;
}

int caySteiner() {
    vector<vector<pair<int, int>>> ke(n + 1);
    for (const Canh &c : canh) {
        ke[c.u].push_back({c.v, c.w});
        ke[c.v].push_back({c.u, c.w});
    }

    vector<vector<int>> f(1 << k, vector<int>(n + 1, VO_CUNG));
    for (int i = 0; i < k; i++) f[1 << i][tram[i]] = 0;

    for (int s = 1; s < (1 << k); s++) {
        for (int con = (s - 1) & s; con > 0; con = (con - 1) & s) {
            for (int u = 1; u <= n; u++) f[s][u] = min(f[s][u], f[con][u] + f[s ^ con][u]);
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> hang;
        for (int u = 1; u <= n; u++) {
            if (f[s][u] < VO_CUNG) hang.push({f[s][u], u});
        }

        while (!hang.empty()) {
            auto [d, u] = hang.top();
            hang.pop();
            if (d != f[s][u]) continue;

            for (auto [v, w] : ke[u]) {
                if (d + w < f[s][v]) {
                    f[s][v] = d + w;
                    hang.push({f[s][v], v});
                }
            }
        }
    }

    return *min_element(f.back().begin(), f.back().end());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k >> m >> loai;

    tram.resize(k);
    for (int &u : tram) cin >> u;

    canh.resize(m);
    for (Canh &c : canh) cin >> c.u >> c.v >> c.w;
    sort(canh.begin(), canh.end(), [](const Canh &a, const Canh &b) { return a.w < b.w; });

    if (loai == 1) {
        vector<bool> tatCa(n + 1, true);
        tatCa[0] = false;

        cout << (k == n ? cayKhung(tatCa) : caySteiner()) << '\n';
        return 0;
    }

    int ketQua = VO_CUNG;
    for (int s = 0; s < (1 << k); s++) {
        vector<bool> dung(n + 1, true);
        dung[0] = false;
        for (int i = 0; i < k; i++) dung[tram[i]] = s >> i & 1;

        ketQua = min(ketQua, cayKhung(dung));
    }

    cout << ketQua << '\n';

    return 0;
}
