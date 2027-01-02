// Lật domino - xử lí từng quân, O((n + k) log k)
//
// Xét một quân có hai số nho < lon và một truy vấn t:
//   - t < nho: không bao giờ lật;
//   - nho <= t < lon: sau truy vấn, mặt trên chắc chắn là lon;
//   - t >= lon: luôn lật.
//
// Vậy chỉ cần tìm truy vấn cuối cùng thuộc loại giữa. Sau nó, số lần lật bằng số truy vấn
// có t >= lon. Nếu không có truy vấn loại giữa thì tính từ trạng thái ban đầu.
//
// Tìm truy vấn cuối trong một khoảng giá trị: bảng thưa trên các truy vấn đã sắp theo t.
// Đếm truy vấn có t >= lon và đứng sau một vị trí: xét các quân theo lon giảm dần, dùng cây
// Fenwick.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i] >> b[i];

    vector<pair<int, int>> hoi(k);    // (t, thứ tự tính từ 1)

    for (int j = 0; j < k; j++) {
        cin >> hoi[j].first;
        hoi[j].second = j + 1;
    }

    sort(hoi.begin(), hoi.end());

    // bang[i][j]: thứ tự lớn nhất trong 2^i truy vấn kể từ vị trí j.
    vector<vector<int>> bang(1, vector<int>(k));
    for (int j = 0; j < k; j++) bang[0][j] = hoi[j].second;

    for (int i = 1; (1 << i) <= k; i++) {
        bang.push_back(vector<int>(k - (1 << i) + 1));

        for (int j = 0; j + (1 << i) <= k; j++)
            bang[i][j] = max(bang[i - 1][j], bang[i - 1][j + (1 << (i - 1))]);
    }

    vector<int> thuTu(n);
    iota(thuTu.begin(), thuTu.end(), 0);
    sort(thuTu.begin(), thuTu.end(),
         [&](int x, int y) { return max(a[x], b[x]) > max(a[y], b[y]); });

    vector<int> cay(k + 1, 0);
    int chuaThem = k - 1, daThem = 0;
    long long dapAn = 0;

    for (int i : thuTu) {
        int nho = min(a[i], b[i]), lon = max(a[i], b[i]);

        // Thêm mọi truy vấn có t >= lon vào cây.
        for (; chuaThem >= 0 && hoi[chuaThem].first >= lon; chuaThem--) {
            daThem++;
            for (int x = hoi[chuaThem].second; x <= k; x += x & -x) cay[x]++;
        }

        // Các truy vấn có nho <= t < lon nằm ở vị trí [l, r).
        int l = lower_bound(hoi.begin(), hoi.end(), make_pair(nho, 0)) - hoi.begin();
        int r = lower_bound(hoi.begin(), hoi.end(), make_pair(lon, 0)) - hoi.begin();

        int cuoi = 0, tren = a[i];

        if (l < r) {
            int bac = __lg(r - l);
            cuoi = max(bang[bac][l], bang[bac][r - (1 << bac)]);
            tren = lon;
        }

        int soLanLat = daThem;
        for (int x = cuoi; x > 0; x -= x & -x) soLanLat -= cay[x];

        dapAn += soLanLat % 2 == 0 ? tren : nho + lon - tren;
    }

    cout << dapAn << endl;

    return 0;
}
