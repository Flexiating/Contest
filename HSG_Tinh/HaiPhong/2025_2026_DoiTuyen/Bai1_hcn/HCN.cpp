// Đếm điểm trên cạnh hình chữ nhật - tìm kiếm nhị phân, O((n + q) log n)
//
// Với mỗi hoành độ x, lưu dãy tung độ của các điểm có hoành độ đó; tương tự với mỗi tung độ.
// Số điểm trên một cạnh được đếm bằng tìm kiếm nhị phân.
//
// Hai cạnh đứng tính cả bốn góc, hai cạnh ngang thì bỏ góc để không đếm trùng.

#include <bits/stdc++.h>
using namespace std;

int demTrong(const map<int, vector<int>> &nhom, int khoa, int l, int r) {
    auto it = nhom.find(khoa);
    if (it == nhom.end() || l > r) return 0;

    const vector<int> &v = it->second;

    return upper_bound(v.begin(), v.end(), r) - lower_bound(v.begin(), v.end(), l);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    map<int, vector<int>> theoX, theoY;

    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        theoX[x].push_back(y);
        theoY[y].push_back(x);
    }

    for (auto &[x, ds] : theoX) sort(ds.begin(), ds.end());
    for (auto &[y, ds] : theoY) sort(ds.begin(), ds.end());

    while (q--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        int dem = demTrong(theoX, x1, y1, y2);
        dem += demTrong(theoX, x2, y1, y2);
        dem += demTrong(theoY, y1, x1 + 1, x2 - 1);
        dem += demTrong(theoY, y2, x1 + 1, x2 - 1);

        cout << dem << '\n';
    }

    return 0;
}
