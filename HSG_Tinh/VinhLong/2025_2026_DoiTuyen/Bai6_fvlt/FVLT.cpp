// Vùng liên thông - thêm dần đỉnh, hợp nhất các tập
//
// Xử lí các truy vấn theo K tăng dần. Khi K tăng lên một, đỉnh K xuất hiện cùng các
// cạnh nối nó với đỉnh nhỏ hơn. Mỗi tập giữ danh sách đỉnh; khi nối hai tập thì
// chuyển tập nhỏ vào tập lớn, nên mỗi đỉnh bị chuyển không quá log N lần.
//
// Trả lời một truy vấn là chép danh sách của tập chứa V rồi sắp xếp, nên thời gian
// phụ thuộc vào số đỉnh phải in.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> x(m), y(m);
    for (int &u : x) cin >> u;
    for (int &u : y) cin >> u;

    // Cạnh (x, y) xuất hiện khi K đạt tới đỉnh lớn hơn.
    vector<vector<int>> keNhoHon(n + 1);
    for (int i = 0; i < m; i++) keNhoHon[max(x[i], y[i])].push_back(min(x[i], y[i]));

    int q;
    cin >> q;

    vector<vector<pair<int, int>>> truyVan(n + 1);    // theo K: (V, số thứ tự)

    for (int i = 0; i < q; i++) {
        int k, v;
        cin >> k >> v;
        truyVan[k].push_back({v, i});
    }

    vector<int> tap(n + 1);              // tap[u]: số hiệu tập chứa u
    vector<vector<int>> dinh(n + 1);     // các đỉnh của mỗi tập
    vector<vector<int>> traLoi(q);

    for (int k = 1; k <= n; k++) {
        tap[k] = k;
        dinh[k] = {k};

        for (int u : keNhoHon[k]) {
            int lon = tap[k], nho = tap[u];

            if (lon == nho) continue;
            if (dinh[lon].size() < dinh[nho].size()) swap(lon, nho);

            for (int v : dinh[nho]) {
                tap[v] = lon;
                dinh[lon].push_back(v);
            }

            vector<int>().swap(dinh[nho]);
        }

        for (auto [v, i] : truyVan[k]) {
            traLoi[i] = dinh[tap[v]];
            sort(traLoi[i].begin(), traLoi[i].end());
        }
    }

    for (const vector<int> &ds : traLoi) {
        for (int i = 0; i < (int)ds.size(); i++) cout << (i == 0 ? "" : " ") << ds[i];
        cout << '\n';
    }

    return 0;
}
