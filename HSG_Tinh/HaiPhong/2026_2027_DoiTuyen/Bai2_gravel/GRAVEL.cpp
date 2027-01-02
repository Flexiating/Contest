// Trò chơi viên sỏi - xếp ba lô trên bitset, O(n^2 * W / 64)
//
// Sắp các viên theo giá trị tăng dần. Gọi B là người có chủ tướng yếu hơn, A là người còn
// lại. Chọn mức t: B chỉ được lấy các viên 0 .. t.
//
//   - Các viên 0 .. t: mỗi viên cho A, cho B hoặc bỏ. lech là tập các giá trị
//     (tổng của B - tổng của A) tạo được.
//   - Các viên sau t: mỗi viên cho A hoặc bỏ. Nếu chủ tướng của A là viên h thì A lấy viên h
//     và một số viên nằm giữa t và h. Tổng các viên này phải nằm trong tập lech.
//
// Với mỗi t, cho h tăng dần và cập nhật tập tổng của các viên ở giữa.

#include <bits/stdc++.h>
using namespace std;

const int NUA = 150000;    // mỗi người lấy không quá một nửa tổng trọng lượng

bitset<2 * NUA + 1> lech;    // độ lệch d lưu ở ô d + NUA
bitset<NUA + 1> lechDuong, tongGiua;

int main() {
    int n;
    cin >> n;

    vector<pair<int, int>> soi(n);    // (giá trị, trọng lượng)
    for (auto &[v, w] : soi) cin >> w;
    for (auto &[v, w] : soi) cin >> v;

    sort(soi.begin(), soi.end());

    lech[NUA] = true;
    int dapAn = 0;

    for (int t = 0; t < n; t++) {
        auto [v, w] = soi[t];
        lech |= (lech << w) | (lech >> w);

        // Viên cuối cũng không cho kết quả tốt hơn thì dừng.
        if (soi[n - 1].first - v <= dapAn) break;

        for (int d = 0; d <= NUA; d++) lechDuong[d] = lech[d + NUA];

        tongGiua.reset();
        tongGiua[0] = true;

        for (int h = t + 1; h < n; h++) {
            bitset<NUA + 1> coVienH = tongGiua << soi[h].second;

            if (soi[h].first - v > dapAn && (coVienH & lechDuong).any()) dapAn = soi[h].first - v;

            tongGiua |= coVienH;
        }
    }

    cout << dapAn << endl;

    return 0;
}
