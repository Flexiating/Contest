// Số chính phương - tính trước và tổng cộng dồn, O(1000 * sqrt + T)
//
// Chỉ có 1000 số chính phương không quá 10^6. Với mỗi số, tính tổng các ước rồi kiểm tra tổng này có phải số nguyên tố không.
// Lưu tổng cộng dồn của các số chính phương và số lượng số thỏa mãn, mỗi câu hỏi [A, B] ứng với các căn từ trần(sqrt(A)) tới
// sàn(sqrt(B)).

#include <bits/stdc++.h>
using namespace std;

const int MAX_CAN = 1000;

bool laNguyenTo(int x) {
    if (x < 2) return false;
    for (int i = 2; i * i <= x; i++) if (x % i == 0) return false;
    return true;
}

int tongUoc(int x) {
    int tong = 0;
    for (int i = 1; i * i <= x; i++) {
        if (x % i != 0) continue;
        tong += i;
        if (i != x / i) tong += x / i;
    }
    return tong;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<long long> tong(MAX_CAN + 1, 0);
    vector<int> dem(MAX_CAN + 1, 0);
    for (int c = 1; c <= MAX_CAN; c++) {
        tong[c] = tong[c - 1] + c * c;
        dem[c] = dem[c - 1] + laNguyenTo(tongUoc(c * c));
    }

    // Số chính phương lớn nhất không quá x có căn là can[x].
    vector<int> can(MAX_CAN * MAX_CAN + 1, 0);
    for (int x = 1; x <= MAX_CAN * MAX_CAN; x++) {
        can[x] = can[x - 1];
        if ((can[x] + 1) * (can[x] + 1) <= x) can[x]++;
    }

    int t;
    cin >> t;
    while (t--) {
        int a, b;
        cin >> a >> b;
        cout << tong[can[b]] - tong[can[a - 1]] << ' ' << dem[can[b]] - dem[can[a - 1]] << '\n';
    }

    return 0;
}
