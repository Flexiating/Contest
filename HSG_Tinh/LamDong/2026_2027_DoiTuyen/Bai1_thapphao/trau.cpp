// Lời giải trâu: thử đặt từng phao, từ lớn tới bé, lên mọi tháp đặt được.

#include <bits/stdc++.h>
using namespace std;

string s;

// Chỉ cần nhớ số tháp có đỉnh đỏ và số tháp có đỉnh xanh.
int thu(int i, int l, int dinhDo, int dinhXanh) {
    if (i < l) return dinhDo + dinhXanh;

    int totNhat;

    if (s[i] == 'R') {
        totNhat = thu(i - 1, l, dinhDo + 1, dinhXanh);
        if (dinhXanh) totNhat = min(totNhat, thu(i - 1, l, dinhDo + 1, dinhXanh - 1));
    } else {
        totNhat = thu(i - 1, l, dinhDo, dinhXanh + 1);
        if (dinhDo) totNhat = min(totNhat, thu(i - 1, l, dinhDo - 1, dinhXanh + 1));
    }

    return totNhat;
}

int main() {
    int n, q;
    cin >> n >> q >> s;

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << thu(r - 1, l - 1, 0, 0) << '\n';
    }

    return 0;
}
