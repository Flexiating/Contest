// Tên gọi - duyệt từng xâu, O(tổng độ dài)
//
// Các chữ W, A, R cắt mỗi xâu thành nhiều đoạn. Tên dài nhất luôn là một đoạn trọn vẹn giữa hai chữ cấm, nên chỉ cần
// tìm độ dài lớn nhất của các đoạn và đếm số đoạn có độ dài đó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int daiNhat = 0;
    int soTen = 0;

    while (n--) {
        string s;
        cin >> s;
        s += 'W';    // chữ cấm ở cuối để kết thúc đoạn cuối cùng

        int dai = 0;

        for (char c : s) {
            if (c != 'W' && c != 'A' && c != 'R') {
                dai++;
                continue;
            }

            if (dai > daiNhat) {
                daiNhat = dai;
                soTen = 1;
            } else if (dai == daiNhat) {
                soTen++;
            }

            dai = 0;
        }
    }

    if (daiNhat == 0) {
        cout << "NO" << endl;
    } else {
        cout << daiNhat << ' ' << soTen << endl;
    }

    return 0;
}
