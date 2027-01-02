// Sắp xếp - tính trực tiếp, O(1) cho mỗi câu hỏi
//
// Xếp các màu theo vòng tròn 0, 1, ..., K - 1 thì cách 2 chỉ là bắt đầu từ màu X thay vì màu 0.
// Vậy số thứ D của cách 2 là số thứ D + (số sản phẩm của các màu 0 .. X - 1) của cách 1, vượt
// quá N + 1 thì quay lại đầu.
//
// Gọi q = N / K, r = N % K. Các màu 0 .. r có q + 1 sản phẩm, các màu còn lại có q sản phẩm. Từ
// đó tìm được màu và vị trí trong nhóm. Nhóm màu c có các số c, c + K, c + 2K, ... xếp giảm dần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int soCau;
    cin >> soCau;

    while (soCau--) {
        long long n, k, x, d;
        cin >> n >> k >> x >> d;

        long long q = n / k, r = n % k;

        long long truoc = x * q + min(x, r + 1);
        long long viTri = (truoc + d - 1) % (n + 1);    // tính từ 0

        long long nhomLon = (r + 1) * (q + 1);    // tổng số sản phẩm của các màu 0 .. r
        long long mau, trongNhom, soLuong;

        if (viTri < nhomLon) {
            soLuong = q + 1;
            mau = viTri / soLuong;
            trongNhom = viTri % soLuong;
        } else {
            soLuong = q;
            mau = r + 1 + (viTri - nhomLon) / soLuong;
            trongNhom = (viTri - nhomLon) % soLuong;
        }

        cout << mau + (soLuong - 1 - trongNhom) * k << '\n';
    }

    return 0;
}
