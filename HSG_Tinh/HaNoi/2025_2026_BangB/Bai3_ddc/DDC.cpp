// Đếm đoạn con - O(N log N)
//
// Chọn một giá trị bị loại e, ba giá trị còn lại phải xuất hiện bằng nhau.
// Các số bằng e cắt dãy thành nhiều khúc; đoạn con phải nằm gọn trong một
// khúc. Trong một khúc, gọi d1, d2 là độ chênh số lần xuất hiện của giá trị
// thứ hai, thứ ba so với giá trị thứ nhất. Hai vị trí cùng khúc và cùng
// (d1, d2) cho một đoạn con thoả mãn.
//
// Ghi (khúc, d1, d2) thành một số 64 bit, sắp xếp rồi đếm cặp bằng nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    const long long LECH = 1 << 20;   // để d1, d2 không âm
    long long dapAn = 0;

    for (int e = 0; e < 4; e++) {
        int thuTu[4], dem = 0;

        for (int v = 0; v < 4; v++) {
            if (v != e) thuTu[v] = dem++;
        }

        vector<unsigned long long> trangThai;
        trangThai.reserve(n + 1);

        long long khuc = 0, d1 = 0, d2 = 0;

        auto ghi = [&]() {
            trangThai.push_back((unsigned long long) khuc << 42 | (d1 + LECH) << 21 | (d2 + LECH));
        };

        ghi();

        for (int x : a) {
            if (x == e) {
                khuc++;
                d1 = d2 = 0;
            } else if (thuTu[x] == 0) {
                d1--;
                d2--;
            } else if (thuTu[x] == 1) {
                d1++;
            } else {
                d2++;
            }

            ghi();
        }

        sort(trangThai.begin(), trangThai.end());

        long long lap = 0;

        for (size_t i = 1; i < trangThai.size(); i++) {
            lap = (trangThai[i] == trangThai[i - 1] ? lap + 1 : 0);
            dapAn += lap;
        }
    }

    cout << dapAn << '\n';

    return 0;
}
