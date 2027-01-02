// Kí tự tốt - tổng tiền tố và đếm cặp, O(26 * N)
//
// Với mỗi chữ cái c, đặt chữ c bằng +1, chữ khác bằng -1. Trong một xâu con, 2 * (số chữ c) - độ dài chính là tổng của xâu con đó.
// Vậy cần đếm các cặp i < j có S[j] - S[i] = K, với S là tổng tiền tố.
//
// Cách đếm này tính cả xâu con không có chữ c nào, khi đó tổng bằng -độ dài. Nếu K < 0 thì phải bớt đi các xâu con độ dài -K
// không chứa c, vì chữ không có mặt thì không phải là kí tự tốt của xâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, k;
        string a;
        cin >> n >> k >> a;

        vector<int> soLan(2 * n + 1);
        long long ketQua = 0;

        for (char c = 'a'; c <= 'z'; c++) {
            if (a.find(c) == string::npos) continue;

            fill(soLan.begin(), soLan.end(), 0);
            int s = n, khongCoC = 0;   // tổng tiền tố được dời đi n để không âm
            soLan[s]++;

            for (char x : a) {
                s += x == c ? 1 : -1;
                khongCoC = x == c ? 0 : khongCoC + 1;

                int can = s - k;
                if (can >= 0 && can <= 2 * n) ketQua += soLan[can];
                if (k < 0 && khongCoC >= -k) ketQua--;

                soLan[s]++;
            }
        }

        cout << ketQua << '\n';
    }

    return 0;
}
