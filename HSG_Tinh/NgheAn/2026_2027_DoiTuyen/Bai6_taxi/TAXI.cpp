// Taxi - tham lam trên cây, O(N)
//
// Coi mỗi chuyến là một hoặc hai "nửa chuyến" đi từ dưới lên rồi gặp nhau. Số chuyến bằng số
// nửa chuyến trừ số lần ghép đôi, nên cần ít nửa chuyến và ghép được nhiều nhất.
//
// Với mỗi đỉnh v, giữ số nửa chuyến còn mở đi từ v lên cha:
//   - nhieu[v]: khi chưa ghép đôi nào trong cây con của v;
//   - it[v]: khi đã ghép nhiều nhất có thể. Mọi giá trị cùng tính chẵn lẻ nằm giữa đều được.
//
// Gọi S là tổng nhieu của các con.
//   - Nếu S <= p[v]: mọi nửa chuyến phải đi qua v, mở thêm p[v] - S nửa chuyến mới. Khi đó
//     nhieu[v] = it[v] = p[v].
//   - Nếu S > p[v]: ghép tại v. Mỗi lần ghép làm số chuyến qua v giảm 1, nên số nửa chuyến
//     còn mở ít nhất là 2 * p[v] - S. Hai nửa ghép với nhau phải đến từ hai con khác nhau: nếu
//     con c có quá nhiều thì còn dư nhieu[c] - (S - nhieu[c]). Để giảm phần dư, ghép trước
//     trong cây con của c: mỗi lần như vậy làm phần dư giảm 2 nhưng cũng làm số chuyến qua v
//     giảm 2, tức là mức 2 * p[v] - S tăng 2. Chọn số lần ghép sao cho hai mức cân bằng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> p(n + 1);
    for (int i = 1; i <= n; i++) cin >> p[i];

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> cha(n + 1, 0), thuTu = {1};

    for (int i = 0; i < n; i++)
        for (int v : ke[thuTu[i]])
            if (v != cha[thuTu[i]]) {
                cha[v] = thuTu[i];
                thuTu.push_back(v);
            }

    vector<long long> nhieu(n + 1, 0), it(n + 1, 0);
    long long tongNua = 0;    // tổng số nửa chuyến đã mở

    for (int i = n - 1; i >= 0; i--) {
        int v = thuTu[i], lon = 0;
        long long s = 0;

        for (int c : ke[v]) {
            if (c == cha[v]) continue;

            s += nhieu[c];
            if (nhieu[c] > nhieu[lon]) lon = c;
        }

        if (s <= p[v]) {
            tongNua += p[v] - s;
            nhieu[v] = it[v] = p[v];
            continue;
        }

        nhieu[v] = s;

        long long mucPhu = 2 * p[v] - s;                      // do số chuyến qua v
        long long mucDu = nhieu[lon] - (s - nhieu[lon]);      // do một con có quá nhiều
        long long mucLe = s % 2;
        long long ghepTruoc = 0;

        if (mucDu > max(mucPhu, mucLe)) {
            // Cần mucDu - 2t <= max(mucPhu + 2t, mucLe), chọn t nhỏ nhất.
            long long canBang = (mucDu - mucPhu + 3) / 4;
            long long toiLe = (mucDu - mucLe + 1) / 2;
            ghepTruoc = min({canBang, toiLe, (nhieu[lon] - it[lon]) / 2});
        }

        it[v] = max({mucPhu + 2 * ghepTruoc, mucDu - 2 * ghepTruoc, mucLe});

        // Ghép trước ít hơn một lần có thể tốt hơn do làm tròn.
        if (ghepTruoc > 0) {
            ghepTruoc--;
            it[v] = min(it[v], max({mucPhu + 2 * ghepTruoc, mucDu - 2 * ghepTruoc, mucLe}));
        }
    }

    // Các nửa chuyến còn mở ở gốc trở thành những chuyến riêng.
    cout << (tongNua + it[1]) / 2 << endl;

    return 0;
}
