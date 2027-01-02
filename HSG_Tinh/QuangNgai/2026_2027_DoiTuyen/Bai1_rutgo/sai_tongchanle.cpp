// Sai: xét tính chẵn lẻ của tổng số lượt khi mỗi lượt chỉ rút một que.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    cin >> q;
    while (q--) {
        long long n, s = 0, a;
        cin >> n;
        while (n--) cin >> a, s += max(0LL, a - 1);
        cout << (s % 2 ? 'A' : 'B') << '\n';
    }
    return 0;
}
