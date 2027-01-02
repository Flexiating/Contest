// Nóng lên - ngăn xếp đơn điệu và tìm kiếm nhị phân, O(n log n)
//
// Cố định ngày cuối R. Ngày đầu L phải thoả mãn hai điều:
//   - a_L không lớn hơn mọi ngày từ L tới R: L nằm trong ngăn xếp không giảm (các ngày mà
//     phía sau chưa có ngày nào lạnh hơn hẳn);
//   - không có ngày nào trong đoạn nóng hơn a_R: L đứng sau ngày gần nhất nóng hơn hẳn a_R.
//
// Với mỗi R, đếm số phần tử của ngăn xếp đứng sau vị trí đó bằng tìm kiếm nhị phân.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 1);
    vector<int> lanh;    // các ngày có thể làm ngày đầu
    vector<int> nong;    // các ngày có thể là ngày gần nhất nóng hơn
    long long dapAn = 0;

    for (int r = 1; r <= n; r++) {
        cin >> a[r];

        while (!lanh.empty() && a[lanh.back()] > a[r]) lanh.pop_back();
        lanh.push_back(r);

        while (!nong.empty() && a[nong.back()] <= a[r]) nong.pop_back();
        int chan = nong.empty() ? 0 : nong.back();
        nong.push_back(r);

        dapAn += lanh.end() - upper_bound(lanh.begin(), lanh.end(), chan);
    }

    cout << dapAn << endl;

    return 0;
}
