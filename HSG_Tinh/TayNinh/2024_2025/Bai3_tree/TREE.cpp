// Bảo tồn rừng - xử lí ngoại tuyến, O(q log q)
//
// Đọc hết thao tác và dựng cây gồm mọi đỉnh từng được thêm. Đánh số các đỉnh theo
// thứ tự duyệt sâu thì mỗi cây con là một đoạn liên tiếp.
//
//   - Thêm đỉnh u: cộng 1 tại vị trí của u.
//   - Hỏi u: tính tổng trên đoạn ứng với cây con của u.
//   - Xoá cây con gốc u đang có s đỉnh: cộng -s tại vị trí của u. Khi đó mọi cây con
//     chứa u đều mất đúng s đỉnh; các đỉnh bên trong không bao giờ được hỏi lại.

#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    vector<int> cay;

    explicit Fenwick(int n) : cay(n + 1, 0) {}

    void cong(int i, int x) {
        for (; i < (int)cay.size(); i += i & -i) cay[i] += x;
    }

    int tongDau(int i) const {
        int tong = 0;

        for (; i > 0; i -= i & -i) tong += cay[i];
        return tong;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    vector<pair<char, int>> thaoTac(q);
    vector<int> cha = {-1};

    for (auto &[loai, u] : thaoTac) {
        cin >> loai >> u;
        if (loai == '+') cha.push_back(u);
    }

    int n = cha.size();

    // Con luôn có số lớn hơn cha, nên tính cỡ cây con từ dưới lên bằng một vòng lặp.
    vector<int> co(n, 1);
    for (int u = n - 1; u >= 1; u--) co[cha[u]] += co[u];

    // vao[u]: vị trí của u theo thứ tự duyệt sâu; keTiep[u]: vị trí cho con tiếp theo.
    vector<int> vao(n), keTiep(n);
    vao[0] = 1;
    keTiep[0] = 2;

    for (int u = 1; u < n; u++) {
        vao[u] = keTiep[cha[u]];
        keTiep[cha[u]] += co[u];
        keTiep[u] = vao[u] + 1;
    }

    Fenwick cay(n);
    cay.cong(vao[0], 1);

    auto demDinh = [&](int u) {
        return cay.tongDau(vao[u] + co[u] - 1) - cay.tongDau(vao[u] - 1);
    };

    int dinhMoi = 0;

    for (auto [loai, u] : thaoTac) {
        if (loai == '+') cay.cong(vao[++dinhMoi], 1);
        if (loai == '-') cay.cong(vao[u], -demDinh(u));
        if (loai == '?') cout << demDinh(u) << '\n';
    }

    return 0;
}
