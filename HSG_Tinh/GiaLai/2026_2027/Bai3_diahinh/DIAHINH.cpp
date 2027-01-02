// Robot địa hình - dãy con tăng rồi giảm có trọng số, O(n log n)
//
// Gọi tang[i] là tổng năng lượng lớn nhất của một dãy tăng nghiêm ngặt kết thúc ở trạm i, giam[i] là của một dãy giảm nghiêm
// ngặt bắt đầu ở trạm i. Nếu trạm i là đỉnh thì tổng là tang[i] + giam[i] - nangLuong[i]. Công thức này gồm luôn các trường
// hợp chỉ có một trạm, chỉ tăng hoặc chỉ giảm.
//
// Mỗi mảng tính bằng cây Fenwick lưu giá trị lớn nhất theo độ cao đã nén.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n), nangLuong(n, 0);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        for (int x = a[i]; x > 0; x /= 10) nangLuong[i] += x % 10;
    }

    vector<int> b = a;
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());

    // Duyệt các trạm theo thứ tự cho trước, tìm tổng lớn nhất của dãy tăng kết thúc ở từng trạm.
    auto tinh = [&](const vector<int> &thuTu) {
        vector<int> cay(b.size() + 1, 0), ketQua(n);

        for (int i : thuTu) {
            int hang = lower_bound(b.begin(), b.end(), a[i]) - b.begin();

            int tot = 0;
            for (int p = hang; p > 0; p -= p & -p) tot = max(tot, cay[p]);

            ketQua[i] = tot + nangLuong[i];
            for (int p = hang + 1; p <= (int)b.size(); p += p & -p) cay[p] = max(cay[p], ketQua[i]);
        }

        return ketQua;
    };

    vector<int> thuTu(n);
    iota(thuTu.begin(), thuTu.end(), 0);

    vector<int> tang = tinh(thuTu);
    reverse(thuTu.begin(), thuTu.end());
    vector<int> giam = tinh(thuTu);

    int ketQua = 0;
    for (int i = 0; i < n; i++) ketQua = max(ketQua, tang[i] + giam[i] - nangLuong[i]);

    cout << ketQua << '\n';

    return 0;
}
