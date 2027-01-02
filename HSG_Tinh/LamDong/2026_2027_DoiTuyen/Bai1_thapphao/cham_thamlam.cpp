// Chậm: với mỗi câu hỏi, xếp tham lam từng phao, O(n * q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string s;
    cin >> n >> q >> s;

    while (q--) {
        int l, r, dinhDo = 0, dinhXanh = 0;
        cin >> l >> r;

        for (int i = r - 1; i >= l - 1; i--) {
            if (s[i] == 'R') {
                if (dinhXanh) dinhXanh--;
                dinhDo++;
            } else {
                if (dinhDo) dinhDo--;
                dinhXanh++;
            }
        }

        cout << dinhDo + dinhXanh << '\n';
    }

    return 0;
}
