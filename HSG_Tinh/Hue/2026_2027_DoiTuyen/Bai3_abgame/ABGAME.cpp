// Trò chơi - tìm kiếm nhị phân theo kết quả, O(N log)
//
// Hỏi: An có thể làm cho mọi đoạn có tổng không quá S hay không? Đi từ trái sang phải, giữ
// tổng lớn nhất của đoạn kết thúc ở i. Khi tổng vượt quá S thì bớt đúng phần vượt tại i: bớt
// càng muộn thì càng có lợi cho các đoạn phía sau. Tổng phần bớt là số ít nhất cần dùng.
//
// Nếu cần không quá K thì S đạt được (phần còn dư bớt ở đâu cũng không làm kết quả tăng).
// S càng lớn càng dễ đạt, nên tìm kiếm nhị phân. S có thể âm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    auto datDuoc = [&](long long s) {
        long long tong = 0, daBot = 0;

        for (long long x : a) {
            tong = max(tong, 0LL) + x;

            if (tong > s) {
                daBot += tong - s;
                tong = s;
            }
        }

        return daBot <= k;
    };

    long long khong = -3000000000LL, duoc = 300000000000000LL;

    while (duoc - khong > 1) {
        long long giua = khong + (duoc - khong) / 2;

        if (datDuoc(giua))
            duoc = giua;
        else
            khong = giua;
    }

    cout << duoc << endl;

    return 0;
}
