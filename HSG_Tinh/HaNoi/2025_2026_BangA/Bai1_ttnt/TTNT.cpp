// Trí tuệ nhân tạo - O(1)
//
// Máy chủ lặp lại chu kì dài X + S giây: X giây đầu mở, S giây sau đóng.
// Giây T đứng ở vị trí (T - 1) mod (X + S) của chu kì, tính từ 0.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long x, s, t;
    cin >> x >> s >> t;

    long long viTri = (t - 1) % (x + s);

    cout << (viTri < x ? 1 : 0) << '\n';

    return 0;
}
