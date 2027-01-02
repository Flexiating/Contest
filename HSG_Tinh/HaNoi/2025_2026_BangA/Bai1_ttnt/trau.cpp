// Trí tuệ nhân tạo - lời giải trâu O(T): chạy từng giây.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long x, s, t;
    cin >> x >> s >> t;

    bool mo = true;
    long long conLai = x;

    for (long long giay = 1; giay < t; giay++) {
        conLai--;

        if (conLai == 0) {
            mo = !mo;
            conLai = (mo ? x : s);
        }
    }

    cout << mo << '\n';

    return 0;
}
