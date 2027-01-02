// Ô tô tự động - Dijkstra có thêm trạng thái, O(m log m)
//
// Ở trạm u, muốn đi theo đường màu c thì đó phải là đường duy nhất màu c tại u. Có hai cách:
//   1. đổi màu chính đường muốn đi, mất a (luôn có màu chưa dùng quanh đó);
//   2. đổi màu mọi đường khác cùng màu c tại u, mất tong[u][c] - a.
//
// Nếu vừa tới u bằng một đường mà cách 1 đã đổi màu, và từ u lại dùng cách 2 với cùng màu cũ
// c thì tiền đổi đường vừa đi bị tính hai lần. Vì vậy thêm trạng thái (u, c): vừa tới u bằng
// đường màu c đã được đổi màu nhưng chưa trả tiền; từ đây phải đi tiếp bằng cách 2 với màu
// c, khoản tong[u][c] - a đã gồm cả tiền của đường vừa đi.

#include <bits/stdc++.h>
using namespace std;

struct Duong {
    int toi, mau, gia;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int, 4>> duong(m);
    vector<pair<int, int>> khoa;    // các cặp (trạm, màu) có thật

    for (auto &[u, v, c, a] : duong) {
        cin >> u >> v >> c >> a;
        khoa.push_back({u, c});
        khoa.push_back({v, c});
    }

    sort(khoa.begin(), khoa.end());
    khoa.erase(unique(khoa.begin(), khoa.end()), khoa.end());

    auto soHieu = [&](int u, int c) {
        return int(lower_bound(khoa.begin(), khoa.end(), make_pair(u, c)) - khoa.begin());
    };

    // Mỗi nhóm (trạm, màu) giữ danh sách đường và tổng giá đổi màu.
    int soNhom = khoa.size();
    vector<vector<Duong>> nhom(soNhom);
    vector<long long> tong(soNhom, 0);

    for (auto [u, v, c, a] : duong) {
        int x = soHieu(u, c), y = soHieu(v, c);
        nhom[x].push_back({v, y, a});
        nhom[y].push_back({u, x, a});
        tong[x] += a;
        tong[y] += a;
    }

    // Nút 0 .. soNhom - 1 là trạng thái (trạm, màu), nút soNhom + u là trạm u.
    vector<int> batDau(n + 2, 0);
    for (auto [u, c] : khoa) batDau[u + 1]++;
    for (int u = 1; u <= n + 1; u++) batDau[u] += batDau[u - 1];

    vector<long long> d(soNhom + n + 1, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hang;

    auto capNhat = [&](int nut, long long giaTri) {
        if (giaTri < d[nut]) {
            d[nut] = giaTri;
            hang.push({giaTri, nut});
        }
    };

    capNhat(soNhom + 1, 0);

    while (!hang.empty()) {
        auto [giaTri, nut] = hang.top();
        hang.pop();

        if (giaTri != d[nut]) continue;

        if (nut < soNhom) {
            for (auto [v, nhomV, a] : nhom[nut]) capNhat(soNhom + v, giaTri + tong[nut] - a);
            continue;
        }

        int u = nut - soNhom;

        for (int x = batDau[u]; x < batDau[u + 1]; x++) {
            for (auto [v, nhomV, a] : nhom[x]) {
                capNhat(soNhom + v, giaTri + min<long long>(a, tong[x] - a));
                capNhat(nhomV, giaTri);
            }
        }
    }

    long long dapAn = d[soNhom + n];
    cout << (dapAn == LLONG_MAX ? -1 : dapAn) << endl;

    return 0;
}
