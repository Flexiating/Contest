// Lắp ráp rô-bốt - quy hoạch động với bao lồi, O(N)
//
// Gọi S[i] là tổng i khối lượng đầu, f[i] là chi phí nhỏ nhất cho i linh kiện đầu:
//     f[i] = min(f[j] + (S[i] - S[j])^2 + X) với j < i.
//
// Khai triển: f[i] = S[i]^2 + X + min(-2 * S[j] * S[i] + f[j] + S[j]^2). Mỗi j là một đường
// thẳng, hệ số góc giảm dần và điểm hỏi S[i] tăng dần, nên dùng hàng đợi giữ bao dưới.
//
// S^2 có thể tới 4 * 10^22 nên các phép tính trung gian dùng __int128.

#include <bits/stdc++.h>
using namespace std;

typedef __int128 SoLon;

struct Duong {
    SoLon k, b;
    SoLon tai(SoLon x) const { return k * x + b; }
};

// Đường giữa có thừa không khi đã có đường trái và đường phải.
bool thua(const Duong &trai, const Duong &giua, const Duong &phai) {
    return (phai.b - trai.b) * (trai.k - giua.k) <= (giua.b - trai.b) * (trai.k - phai.k);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;

    deque<Duong> bao = {{0, 0}};
    SoLon s = 0, f = 0;

    for (int i = 1; i <= n; i++) {
        int w;
        cin >> w;
        s += w;

        while (bao.size() >= 2 && bao[1].tai(s) <= bao[0].tai(s)) bao.pop_front();

        f = s * s + x + bao[0].tai(s);

        Duong moi = {-2 * s, f + s * s};
        while (bao.size() >= 2 && thua(bao[bao.size() - 2], bao.back(), moi)) bao.pop_back();

        bao.push_back(moi);
    }

    cout << (long long)f << endl;

    return 0;
}
