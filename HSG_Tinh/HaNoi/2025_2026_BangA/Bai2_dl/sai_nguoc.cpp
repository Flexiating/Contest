// SAI: chỉ giữ đoạn bắt đầu từ vị trí gần nhất thay vì vị trí đầu tiên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    map<int, int> viTri = {{0, 0}};
    int tong = 0, dapAn = 0;

    for (int i = 1; i <= (int) s.size(); i++) {
        tong += (s[i - 1] == 'V' ? 1 : -2);

        if (viTri.count(tong)) dapAn = max(dapAn, i - viTri[tong]);
        viTri[tong] = i;
    }

    cout << dapAn << '\n';
}
