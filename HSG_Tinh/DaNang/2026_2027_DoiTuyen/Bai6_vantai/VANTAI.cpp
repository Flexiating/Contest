// Vận tải - cây khung nhỏ nhất, gộp nhóm, O(m log m)
//
// Thêm các đường theo độ dốc tăng dần. Khi đường có độ dốc w nối hai nhóm A và B, chi phí
// giữa mỗi xã của A và mỗi xã của B đúng bằng w. Vậy mỗi xã của A được cộng w * |B|, mỗi
// xã của B được cộng w * |A|.
//
// Để cộng cho cả nhóm, lưu phần cộng ở gốc nhóm. Mỗi lần gộp tạo một gốc mới, kết quả của
// một xã là tổng các phần cộng trên đường từ nó lên gốc cuối cùng.

#include <bits/stdc++.h>
using namespace std;

vector<int> nhom;

int tim(int x) {
    while (nhom[x] != x) x = nhom[x] = nhom[nhom[x]];

    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int, 3>> duong(m);
    for (auto &[w, x, y] : duong) cin >> x >> y >> w;

    sort(duong.begin(), duong.end());

    nhom.resize(2 * n);
    iota(nhom.begin(), nhom.end(), 0);

    vector<int> kichThuoc(2 * n, 1), cha(2 * n, 0);
    vector<long long> cong(2 * n, 0);
    int gocMoi = n;

    for (auto [w, x, y] : duong) {
        x = tim(x);
        y = tim(y);

        if (x == y) continue;

        gocMoi++;

        cong[x] += 1LL * w * kichThuoc[y];
        cong[y] += 1LL * w * kichThuoc[x];

        kichThuoc[gocMoi] = kichThuoc[x] + kichThuoc[y];
        nhom[x] = nhom[y] = gocMoi;
        cha[x] = cha[y] = gocMoi;
    }

    // Gốc mới luôn có số hiệu lớn hơn các nhóm con, nên dồn từ trên xuống.
    for (int v = gocMoi - 1; v >= 1; v--) cong[v] += cong[cha[v]];

    for (int u = 1; u <= n; u++) cout << cong[u] << " \n"[u == n];

    return 0;
}
