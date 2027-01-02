// Tô màu lưới - quy tắc nhân, O(log(rc))
//
// Tô các ô theo thứ tự từ trái sang phải, từ trên xuống dưới. Khi tới một ô, cạnh trái và cạnh trên của nó đã
// có màu, còn cạnh phải và cạnh dưới thì chưa:
//   - hai cạnh đã tô cùng màu: hai cạnh còn lại phải cùng một màu khác, có 2 cách;
//   - hai cạnh đã tô khác màu: hai cạnh còn lại dùng đúng hai màu đó, có 2 cách.
//
// Các cạnh ở mép trên và mép trái (r + c cạnh) được tô tuỳ ý, 3 cách mỗi cạnh.
// Đáp án là 3^(r + c) * 2^(r * c).

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long luyThua(long long a, long long b) {
    long long ketQua = 1;

    while (b > 0) {
        if (b % 2 == 1) ketQua = ketQua * a % MOD;
        a = a * a % MOD;
        b /= 2;
    }

    return ketQua;
}

int main() {
    long long r, c;
    cin >> r >> c;

    cout << luyThua(3, r + c) * luyThua(2, r * c) % MOD << endl;

    return 0;
}
