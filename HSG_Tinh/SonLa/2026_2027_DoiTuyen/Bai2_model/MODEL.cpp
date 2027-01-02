// Nén mô hình - thử từng chữ số đích, O(10 * n)
//
// Cố định chữ số đích d. Nên đổi các vị trí có chữ số gần d nhất, tức là lấy lần lượt theo khoảng cách 0, 1, 2, ...
//
// Ở cùng khoảng cách t, đổi d + t thành d làm xâu nhỏ đi, nên lấy các vị trí này trước và từ trái sang phải. Đổi d - t thành d
// làm xâu lớn lên, nên lấy sau và từ phải sang trái. Cách này cho xâu nhỏ nhất theo thứ tự từ điển với d cố định.
//
// Trong 10 chữ số đích, chọn kết quả có chi phí nhỏ nhất, rồi tới xâu nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    string s;
    cin >> n >> k >> s;

    pair<int, string> ketQua = {INT_MAX, ""};

    for (int d = 0; d <= 9; d++) {
        string moi = s;
        int chiPhi = 0;
        int conThieu = k - count(s.begin(), s.end(), char('0' + d));

        for (int t = 1; t <= 9 && conThieu > 0; t++) {
            for (int i = 0; i < n && conThieu > 0; i++) {
                if (s[i] - '0' == d + t) {
                    moi[i] = char('0' + d);
                    chiPhi += t;
                    conThieu--;
                }
            }

            for (int i = n - 1; i >= 0 && conThieu > 0; i--) {
                if (s[i] - '0' == d - t) {
                    moi[i] = char('0' + d);
                    chiPhi += t;
                    conThieu--;
                }
            }
        }

        ketQua = min(ketQua, {chiPhi, moi});
    }

    cout << ketQua.first << '\n' << ketQua.second << '\n';

    return 0;
}
