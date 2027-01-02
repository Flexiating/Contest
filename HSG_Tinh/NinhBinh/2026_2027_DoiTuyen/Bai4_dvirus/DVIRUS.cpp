// Virus - mô phỏng chỉ từ những vị trí vừa thay đổi, O(9 * 18 * N)
//
// Giả sử ở giây trước cả virus x và y đều không đổi. Khi đó x không thể ảnh hưởng tới y ở giây này, vì nếu được thì nó đã ảnh hưởng
// từ giây trước. Nếu chỉ y vừa mạnh lên thì x cũng không ảnh hưởng được, vì chênh lệch còn nhỏ hơn trước. Vậy chỉ cần xét ảnh hưởng
// của những virus vừa thay đổi.
//
// Mỗi virus mạnh lên nhiều nhất 9 lần, mỗi lần chỉ xét các vị trí cách nó không quá 9, nên tổng số phép tính là tuyến tính theo N.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string chuoi;
        cin >> chuoi;

        int n = chuoi.size();
        vector<int> s(n), moi(n, -1), vuaDoi(n);   // moi[y] = sức mạnh mới của y, -1 nếu chưa bị ảnh hưởng
        for (int i = 0; i < n; i++) s[i] = chuoi[i] - '0';
        iota(vuaDoi.begin(), vuaDoi.end(), 0);

        int soGiay = 0;
        while (true) {
            vector<int> doiTiep;

            for (int x : vuaDoi) {
                for (int y = max(0, x - s[x]); y <= min(n - 1, x + s[x]); y++) {
                    if (y == x || s[x] - s[y] < abs(x - y)) continue;

                    if (moi[y] < 0) doiTiep.push_back(y);
                    moi[y] = max(moi[y], s[x]);
                }
            }

            if (doiTiep.empty()) break;
            soGiay++;

            for (int y : doiTiep) {
                s[y] = moi[y];
                moi[y] = -1;
            }
            swap(vuaDoi, doiTiep);
        }

        cout << soGiay << '\n';
    }

    return 0;
}
