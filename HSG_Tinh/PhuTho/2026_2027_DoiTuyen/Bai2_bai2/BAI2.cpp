// Quy hoạch - đường quét và cây phân đoạn, O(n * K * log n)
//
// Quét theo x. Cây phân đoạn trên các khoảng y cho biết, trong mỗi nút, số lần cả nút được phủ trọn (daPhu) và phu[t] là tổng độ dài
// được phủ ít nhất t lần, chỉ tính các hình nằm trong cây con của nút, với t từ 0 tới K.
//
// Nếu nút được phủ trọn c lần thì phần được phủ ít nhất t lần là cả nút khi t <= c, ngược lại là phần được hai con phủ ít nhất
// t - c lần.

#include <bits/stdc++.h>
using namespace std;

struct SuKien {
    int x, y1, y2, dau;
};

int n, k;
vector<int> y;
vector<int> daPhu;
vector<array<int, 11>> phu;

void capNhat(int nut, int l, int r) {
    for (int t = 0; t <= k; t++) {
        if (t <= daPhu[nut]) phu[nut][t] = y[r] - y[l];
        else if (r - l == 1) phu[nut][t] = 0;
        else phu[nut][t] = phu[2 * nut][t - daPhu[nut]] + phu[2 * nut + 1][t - daPhu[nut]];
    }
}

// Mỗi nút quản lí đoạn từ y[l] tới y[r].
void them(int nut, int l, int r, int a, int b, int dau) {
    if (b <= l || r <= a) return;

    if (a <= l && r <= b) {
        daPhu[nut] += dau;
    } else {
        int giua = (l + r) / 2;
        them(2 * nut, l, giua, a, b, dau);
        them(2 * nut + 1, giua, r, a, b, dau);
    }
    capNhat(nut, l, r);
}

void dung(int nut, int l, int r) {
    phu[nut].fill(0);
    phu[nut][0] = y[r] - y[l];
    if (r - l == 1) return;

    int giua = (l + r) / 2;
    dung(2 * nut, l, giua);
    dung(2 * nut + 1, giua, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;

    vector<SuKien> suKien;
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        suKien.push_back({x1, y1, y2, 1});
        suKien.push_back({x2, y1, y2, -1});
        y.push_back(y1);
        y.push_back(y2);
    }

    sort(suKien.begin(), suKien.end(), [](const SuKien &a, const SuKien &b) { return a.x < b.x; });
    sort(y.begin(), y.end());
    y.erase(unique(y.begin(), y.end()), y.end());

    int m = y.size();
    daPhu.assign(4 * m, 0);
    phu.resize(4 * m);
    dung(1, 0, m - 1);

    long long ketQua = 0;
    for (int i = 0; i < (int)suKien.size(); i++) {
        if (i > 0) ketQua += 1LL * phu[1][k] * (suKien[i].x - suKien[i - 1].x);

        int a = lower_bound(y.begin(), y.end(), suKien[i].y1) - y.begin();
        int b = lower_bound(y.begin(), y.end(), suKien[i].y2) - y.begin();
        them(1, 0, m - 1, a, b, suKien[i].dau);
    }

    cout << ketQua << '\n';

    return 0;
}
