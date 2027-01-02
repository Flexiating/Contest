// Du lịch - quy hoạch động với cây Li Chao, O(n log C)
//
// Gọi f[i] là tổng điểm lớn nhất khi vừa nghỉ đêm ở thành phố i, và P[i] là tổng (a_t - c)^2 với t từ 1 tới i. Nếu thành phố nghỉ
// đêm ngay trước là j thì
//     f[i] = f[j] + (a_i - a_j)^2 + P[i - 1] - P[j]
//          = a_i^2 + P[i - 1] + (-2 a_j) * a_i + (f[j] + a_j^2 - P[j]).
//
// Mỗi j cho một đường thẳng theo biến a_i. Cần giá trị lớn nhất của các đường thẳng tại điểm a_i, nên dùng cây Li Chao trên đoạn
// [-10^6, 10^6].

#include <bits/stdc++.h>
using namespace std;

const int GIOI_HAN = 1000000;

struct DuongThang {
    long long heSo, tuDo;
    long long tai(long long x) const { return heSo * x + tuDo; }
};

DuongThang cay[1 << 22];

void them(DuongThang d) {
    int nut = 1, l = -GIOI_HAN, r = GIOI_HAN;

    while (true) {
        int giua = l + (r - l) / 2;

        if (d.tai(giua) > cay[nut].tai(giua)) swap(d, cay[nut]);
        if (l == r) return;

        if (d.tai(l) > cay[nut].tai(l)) {
            nut = 2 * nut;
            r = giua;
        } else if (d.tai(r) > cay[nut].tai(r)) {
            nut = 2 * nut + 1;
            l = giua + 1;
        } else {
            return;
        }
    }
}

long long lonNhat(int x) {
    int nut = 1, l = -GIOI_HAN, r = GIOI_HAN;
    long long tot = cay[1].tai(x);

    while (l < r) {
        int giua = l + (r - l) / 2;

        if (x <= giua) {
            nut = 2 * nut;
            r = giua;
        } else {
            nut = 2 * nut + 1;
            l = giua + 1;
        }
        tot = max(tot, cay[nut].tai(x));
    }

    return tot;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long c;
    cin >> n >> c;

    for (DuongThang &d : cay) d = {0, -4000000000000000000LL};

    long long f = 0, tongTruoc = 0;   // tongTruoc = P[i - 1]
    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;

        if (i > 1) f = a * a + tongTruoc + lonNhat(a);

        tongTruoc += (a - c) * (a - c);
        them({-2 * a, f + a * a - tongTruoc});
    }

    cout << f << '\n';

    return 0;
}
