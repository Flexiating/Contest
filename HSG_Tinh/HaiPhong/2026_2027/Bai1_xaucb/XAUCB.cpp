// Xâu cân bằng - tổng cộng dồn, O(|S|)
//
// Coi chữ cái là +1, chữ số là -1. Đoạn con cân bằng khi tổng bằng 0, tức là hai tổng cộng
// dồn ở hai đầu đoạn bằng nhau. Với mỗi giá trị tổng, chỉ cần nhớ lần đầu nó xuất hiện.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int n = s.size();
    vector<int> lanDau(2 * n + 1, -1);    // tổng t lưu ở ô t + n
    lanDau[n] = 0;

    int tong = 0, dapAn = 0;

    for (int i = 1; i <= n; i++) {
        tong += isalpha(s[i - 1]) ? 1 : -1;

        int &dau = lanDau[tong + n];

        if (dau < 0)
            dau = i;
        else
            dapAn = max(dapAn, i - dau);
    }

    cout << dapAn << endl;

    return 0;
}
