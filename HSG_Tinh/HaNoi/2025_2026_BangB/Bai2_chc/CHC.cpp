// Chất hữu cơ - O(N)
//
// Đọc từng chữ cái, rồi đọc số đứng liền sau nó (không có số thì coi là 1).
// Tổng có thể tới khoảng 10^17 nên dùng long long.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    size_t i = 0;
    long long khoiLuong = 0;

    while (i < s.size()) {
        int nguyenTu = (s[i] == 'C' ? 12 : s[i] == 'H' ? 1 : 16);
        i++;

        long long soLuong = 0;
        bool coSo = false;

        while (i < s.size() && isdigit(s[i])) {
            soLuong = soLuong * 10 + (s[i] - '0');
            coSo = true;
            i++;
        }

        khoiLuong += nguyenTu * (coSo ? soLuong : 1);
    }

    cout << khoiLuong << '\n';

    return 0;
}
