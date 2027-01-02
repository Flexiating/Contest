// Dãy con - quy hoạch động theo tính chẵn lẻ, O(n)
//
// Gọi chon[t] và bo[t] là tổng lớn nhất có tính chẵn lẻ t khi phần tử đang xét được chọn và không được chọn. Phần tử được chọn thì
// phần tử ngay trước nó phải bị bỏ.

#include <bits/stdc++.h>
using namespace std;

const long long AM_VO_CUNG = -4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    long long bo[2] = {0, AM_VO_CUNG}, chon[2] = {AM_VO_CUNG, AM_VO_CUNG};

    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;

        long long boMoi[2], chonMoi[2];
        for (int t = 0; t < 2; t++) {
            boMoi[t] = max(bo[t], chon[t]);

            int truoc = (t + a) % 2;   // tính chẵn lẻ của tổng trước khi thêm a
            chonMoi[t] = bo[truoc] < 0 ? AM_VO_CUNG : bo[truoc] + a;
        }

        copy(boMoi, boMoi + 2, bo);
        copy(chonMoi, chonMoi + 2, chon);
    }

    long long ketQua = max(bo[1], chon[1]);
    cout << (ketQua < 0 ? -1 : ketQua) << '\n';

    return 0;
}
