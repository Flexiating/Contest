// Trung tâm dữ liệu - O(N)
//
// j lẻ: điểm có tổng khoảng cách nhỏ nhất là duy nhất, đáp án 1.
//
// j = 2k: đi qua một cạnh, tổng khoảng cách không đổi khi và chỉ khi mỗi bên
// cạnh có đúng k trạm của S. Các điểm tốt nhất vì thế tạo thành một đường đi
// u..v, với k trạm nằm ở phía ngoài u và k trạm nằm ở phía ngoài v. Ta cần
// đường đi dài nhất mà phía ngoài của mỗi đầu có ít nhất k đỉnh.
//
// Đặt gốc ở trọng tâm. Đường đi tốt nhất luôn qua trọng tâm, và phía ngoài
// của một đầu u chính là cây con của u. Vậy đáp án là 1 cộng hai độ sâu lớn
// nhất, lấy ở hai nhánh khác nhau của trọng tâm, trong các đỉnh có cây con
// từ k đỉnh trở lên. Cho k giảm dần và thêm đỉnh vào.

#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> ke;
vector<int> thuTu, cha, doSau, kichThuoc;

void duyet(int goc) {
    thuTu = {goc};
    cha.assign(n + 1, 0);
    doSau.assign(n + 1, 0);
    kichThuoc.assign(n + 1, 1);

    for (size_t i = 0; i < thuTu.size(); i++) {
        int u = thuTu[i];

        for (int v : ke[u]) {
            if (v == cha[u]) continue;

            cha[v] = u;
            doSau[v] = doSau[u] + 1;
            thuTu.push_back(v);
        }
    }

    for (int i = n - 1; i > 0; i--) {
        kichThuoc[cha[thuTu[i]]] += kichThuoc[thuTu[i]];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    ke.resize(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;

        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    duyet(1);

    // Trọng tâm: đỉnh sâu nhất có cây con chiếm ít nhất một nửa.
    int trongTam = 1;

    for (int u : thuTu) {
        if (2 * kichThuoc[u] >= n) trongTam = u;
    }

    duyet(trongTam);

    vector<int> nhanh(n + 1, 0);
    vector<vector<int>> theoCo(n + 1);

    for (int u : thuTu) {
        if (u == trongTam) continue;

        nhanh[u] = (cha[u] == trongTam ? u : nhanh[cha[u]]);
        theoCo[kichThuoc[u]].push_back(u);
    }

    vector<int> dapAn(n + 1, 1);

    int sau1 = 0, nhanh1 = 0;   // độ sâu lớn nhất và nhánh của nó
    int sau2 = 0;               // độ sâu lớn nhất ở nhánh khác

    for (int k = n / 2; k >= 1; k--) {
        for (int u : theoCo[k]) {
            if (nhanh[u] == nhanh1) {
                sau1 = max(sau1, doSau[u]);
            } else if (doSau[u] > sau1) {
                sau2 = sau1;
                sau1 = doSau[u];
                nhanh1 = nhanh[u];
            } else {
                sau2 = max(sau2, doSau[u]);
            }
        }

        dapAn[2 * k] = sau1 + sau2 + 1;
    }

    for (int j = 1; j <= n; j++) cout << dapAn[j] << '\n';

    return 0;
}
