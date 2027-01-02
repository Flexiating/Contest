// Lát sàn - O(1)
//
// Đổi kích thước sàn ra xăng-ti-mét. Theo mỗi chiều chỉ xếp được
// phần nguyên của (chiều dài / cạnh gạch) viên nguyên vẹn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long soSan, dai, rong, canhGach;
    cin >> soSan >> dai >> rong >> canhGach;

    long long gachTheoDai  = dai * 100 / canhGach;
    long long gachTheoRong = rong * 100 / canhGach;

    cout << soSan * gachTheoDai * gachTheoRong << '\n';

    return 0;
}
