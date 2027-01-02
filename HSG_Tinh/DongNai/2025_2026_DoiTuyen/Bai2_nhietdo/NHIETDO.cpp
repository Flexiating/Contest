// Nhiệt độ - hợp nhất các vùng theo chênh lệch tăng dần, O(m * n * log(m * n))
//
// Coi mỗi phòng là một đỉnh, hai phòng kề nhau có cạnh mang độ dài là chênh lệch nhiệt
// độ. Thêm các cạnh từ nhỏ tới lớn. Ngay khi vùng chứa một phòng đánh dấu có từ T phòng
// trở lên, độ dài của cạnh vừa thêm chính là ngưỡng nhỏ nhất của phòng đó.
//
// Mỗi vùng chỉ cần nhớ số phòng và số phòng đánh dấu chưa có ngưỡng.

#include <bits/stdc++.h>
using namespace std;

vector<int> cha, soPhong, chuaCo;

int goc(int u) {
    while (cha[u] != u) u = cha[u] = cha[cha[u]];
    return u;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n, t;
    cin >> m >> n >> t;

    int tongSo = m * n;
    vector<int> nhiet(tongSo);
    for (int &x : nhiet) cin >> x;

    cha.resize(tongSo);
    iota(cha.begin(), cha.end(), 0);
    soPhong.assign(tongSo, 1);
    chuaCo.resize(tongSo);
    for (int &x : chuaCo) cin >> x;

    if (t <= 1) {              // phòng ban đầu đã đủ
        cout << 0 << endl;
        return 0;
    }

    vector<array<int, 3>> canh;    // (chênh lệch, hai phòng)

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int u = i * n + j;

            if (j + 1 < n) canh.push_back({abs(nhiet[u] - nhiet[u + 1]), u, u + 1});
            if (i + 1 < m) canh.push_back({abs(nhiet[u] - nhiet[u + n]), u, u + n});
        }
    }

    sort(canh.begin(), canh.end());

    long long tong = 0;

    for (auto [chenhLech, u, v] : canh) {
        u = goc(u);
        v = goc(v);

        if (u == v) continue;
        if (soPhong[u] < soPhong[v]) swap(u, v);

        cha[v] = u;
        soPhong[u] += soPhong[v];
        chuaCo[u] += chuaCo[v];

        if (soPhong[u] >= t) {
            tong += 1LL * chenhLech * chuaCo[u];
            chuaCo[u] = 0;
        }
    }

    cout << tong << endl;

    return 0;
}
