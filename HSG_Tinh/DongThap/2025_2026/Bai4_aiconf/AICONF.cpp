// Hội thảo - O(N log N)
//
// Cho mọi người đứng thì tổng là tổng b_i * (f_i - s_i). Cho người i ngồi
// thêm được a_i - b_i mỗi đơn vị thời gian. Ở mỗi thời điểm, nên cho ngồi
// những người có a_i - b_i dương lớn nhất, không quá M người.
//
// Quét các mốc thời gian. Giữa hai mốc liên tiếp, tập người có mặt không đổi.
// Sắp các độ chênh giảm dần, cây Fenwick giữ số người và tổng độ chênh của
// những người đang có mặt, đi trên cây để lấy tổng của M người đầu tiên.
//
// Kết quả cuối không quá 10^18 nhưng các tổng trung gian có thể lớn hơn, nên
// dùng __int128.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    struct Nguoi {
        long long chenh;
        int den, ve;
    };

    vector<Nguoi> nguoi;   // chỉ giữ người thích ngồi hơn
    __int128 tong = 0;

    for (int i = 0; i < n; i++) {
        long long a, b;
        int s, f;
        cin >> a >> b >> s >> f;

        tong += (__int128) b * (f - s);

        if (a > b) nguoi.push_back({a - b, s, f});
    }

    sort(nguoi.begin(), nguoi.end(), [](const Nguoi &x, const Nguoi &y) { return x.chenh > y.chenh; });

    int k = nguoi.size();

    // (thời điểm, chỉ số người, +1 đến / -1 về)
    vector<array<int, 3>> moc;

    for (int i = 0; i < k; i++) {
        moc.push_back({nguoi[i].den, i + 1, +1});
        moc.push_back({nguoi[i].ve, i + 1, -1});
    }

    sort(moc.begin(), moc.end());

    vector<int> soNguoi(k + 1, 0);
    vector<long long> tongChenh(k + 1, 0);

    auto tongMNguoi = [&]() {
        int viTri = 0, con = m;
        long long ketQua = 0;

        for (int buoc = 1 << 17; buoc > 0; buoc /= 2) {
            int toi = viTri + buoc;

            if (toi <= k && soNguoi[toi] <= con) {
                viTri = toi;
                con -= soNguoi[toi];
                ketQua += tongChenh[toi];
            }
        }

        return ketQua;
    };

    for (size_t i = 0; i < moc.size(); i++) {
        if (i > 0 && moc[i][0] > moc[i - 1][0]) {
            tong += (__int128) tongMNguoi() * (moc[i][0] - moc[i - 1][0]);
        }

        auto [t, x, dau] = moc[i];

        for (int j = x; j <= k; j += j & -j) {
            soNguoi[j] += dau;
            tongChenh[j] += dau * nguoi[x - 1].chenh;
        }
    }

    cout << (long long) tong << '\n';

    return 0;
}
