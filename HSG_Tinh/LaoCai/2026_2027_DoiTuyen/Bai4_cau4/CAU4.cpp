// Đường đua - quy hoạch động với cây phân đoạn, O((n + m) log n)
//
// Xét các đoạn đường từ trái sang phải. Với mỗi j < i, giữ g[j] là lợi nhuận lớn nhất khi đoạn j không được sửa và mọi đoạn từ
// j + 1 tới i đều được sửa.
//
// Khi thêm đoạn i: mọi g[j] với j < i giảm c_i. Mỗi cuộc đua [l, i] trả p được cộng vào các g[j] với j < l. Kết quả tốt nhất cho i
// đoạn đầu là f[i] = max(f[i - 1], max g[j]), và g[i] = f[i - 1] là trường hợp đoạn i không được sửa.

#include <bits/stdc++.h>
using namespace std;

vector<long long> lonNhat, choThem;

// Cộng x vào các vị trí 0..den.
void congDau(int nut, int l, int r, int den, long long x) {
    if (r <= den) {
        lonNhat[nut] += x;
        choThem[nut] += x;
        return;
    }

    int giua = (l + r) / 2;
    congDau(2 * nut, l, giua, den, x);
    if (den > giua) congDau(2 * nut + 1, giua + 1, r, den, x);

    lonNhat[nut] = max(lonNhat[2 * nut], lonNhat[2 * nut + 1]) + choThem[nut];
}

// Bật vị trí viTri với giá trị x.
void dat(int nut, int l, int r, int viTri, long long x) {
    if (l == r) {
        lonNhat[nut] = x;
        choThem[nut] = 0;
        return;
    }

    x -= choThem[nut];
    int giua = (l + r) / 2;
    if (viTri <= giua) dat(2 * nut, l, giua, viTri, x);
    else dat(2 * nut + 1, giua + 1, r, viTri, x);

    lonNhat[nut] = max(lonNhat[2 * nut], lonNhat[2 * nut + 1]) + choThem[nut];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> c(n + 1);
    for (int i = 1; i <= n; i++) cin >> c[i];

    vector<vector<pair<int, int>>> duaKetThuc(n + 1);
    for (int i = 0; i < m; i++) {
        int l, r, p;
        cin >> l >> r >> p;
        duaKetThuc[r].push_back({l, p});
    }

    lonNhat.assign(4 * n + 4, -1000000000000000000LL);
    choThem.assign(4 * n + 4, 0);

    long long f = 0;
    dat(1, 0, n, 0, 0);

    for (int i = 1; i <= n; i++) {
        congDau(1, 0, n, i - 1, -c[i]);
        for (auto [l, p] : duaKetThuc[i]) congDau(1, 0, n, l - 1, p);

        long long suaDoanI = lonNhat[1];
        dat(1, 0, n, i, f);
        f = max(f, suaDoanI);
    }

    cout << f << '\n';

    return 0;
}
