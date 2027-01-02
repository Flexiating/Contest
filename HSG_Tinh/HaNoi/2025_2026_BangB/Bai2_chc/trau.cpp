// Chất hữu cơ - lời giải đối chiếu: đọc ngược từ phải sang trái.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s, so;
    cin >> s;

    long long tong = 0;

    for (int i = (int) s.size() - 1; i >= 0; i--) {
        if (isdigit(s[i])) {
            so = s[i] + so;
            continue;
        }

        long long soLuong = so.empty() ? 1 : stoll(so);
        tong += soLuong * map<char, int>{{'C', 12}, {'H', 1}, {'O', 16}}[s[i]];
        so.clear();
    }

    cout << tong << '\n';

    return 0;
}
