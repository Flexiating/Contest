// Kinh doanh - tìm kiếm nhị phân và đường kính của tập đỉnh, O(n log n)
//
// Gọi d[u] là khoảng cách từ u tới chi nhánh cũ gần nhất. Xét câu hỏi "có đạt được s không": các đỉnh có
// d[u] > s phải cách chi nhánh mới không quá s. Trên cây, với một tập đỉnh có đường kính L (khoảng cách xa
// nhất giữa hai đỉnh của tập), vị trí tốt nhất cách mọi đỉnh của tập không quá ceil(L / 2). Vậy đạt được s
// khi và chỉ khi ceil(L / 2) <= s.
//
// Vị trí đó không thể là một chi nhánh cũ, vì khi ấy các đỉnh trong tập đã có d[u] <= s.
//
// Đường kính của tập tính bằng quy hoạch động trên cây: với mỗi đỉnh, lưu độ sâu lớn nhất của đỉnh thuộc tập
// trong cây con. Các đỉnh được xếp theo thứ tự duyệt theo chiều rộng nên chỉ cần chạy vòng lặp ngược.

#include <bits/stdc++.h>
using namespace std;

const int VO_CUNG = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> khoangCach(n + 1, VO_CUNG);

    for (int i = 0; i < m; i++) {
        int p;
        cin >> p;
        khoangCach[p] = 0;
    }

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    // thuTu: thứ tự duyệt từ đỉnh 1; cha[i]: vị trí của đỉnh cha trong thứ tự đó
    vector<int> thuTu = {1}, cha = {-1};
    vector<int> dinhCha(n + 1, 0);

    for (int i = 0; i < (int)thuTu.size(); i++) {
        int u = thuTu[i];

        for (int v : ke[u]) {
            if (v == dinhCha[u]) continue;

            dinhCha[v] = u;
            thuTu.push_back(v);
            cha.push_back(i);
        }
    }

    // d[i]: khoảng cách tới chi nhánh cũ gần nhất, tính bằng hai lượt: từ dưới lên rồi từ trên xuống
    vector<int> d(n);
    for (int i = 0; i < n; i++) d[i] = khoangCach[thuTu[i]];

    for (int i = n - 1; i > 0; i--) d[cha[i]] = min(d[cha[i]], d[i] + 1);
    for (int i = 1; i < n; i++) d[i] = min(d[i], d[cha[i]] + 1);

    auto datDuoc = [&](int s) {
        vector<int> sau(n, -VO_CUNG);    // độ sâu lớn nhất của đỉnh thuộc tập trong cây con
        int duongKinh = 0;

        for (int i = n - 1; i >= 0; i--) {
            if (d[i] > s) {
                duongKinh = max(duongKinh, sau[i]);
                sau[i] = max(sau[i], 0);
            }

            if (i > 0) {
                int c = cha[i];
                duongKinh = max(duongKinh, sau[c] + sau[i] + 1);
                sau[c] = max(sau[c], sau[i] + 1);
            }
        }

        return (duongKinh + 1) / 2 <= s;
    };

    int thap = 0;
    int cao = n;

    while (thap < cao) {
        int giua = (thap + cao) / 2;

        if (datDuoc(giua)) {
            cao = giua;
        } else {
            thap = giua + 1;
        }
    }

    cout << thap << endl;

    return 0;
}
