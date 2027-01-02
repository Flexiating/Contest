// Hội thảo tối ưu hóa - quét theo thời gian, O(N log N)
//
// Lúc nào cũng có thể đổi chỗ, nên mỗi khoảng thời gian giữa hai sự kiện liên tiếp
// được xét riêng. Ban đầu cho mọi người có mặt đứng; cho người i ngồi thì lợi thêm
// a_i - b_i. Vậy cần cộng M số lớn nhất trong các hiệu dương a_i - b_i.
//
// Giữ hai tập: dangNgoi gồm tối đa M người có hiệu lớn nhất, dangCho gồm những
// người còn lại có hiệu dương.

#include <bits/stdc++.h>
using namespace std;

struct SuKien {
    int thoiGian;
    int nguoi;
    bool den;     // true: tới, false: về
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> dung(n), loi(n);
    vector<SuKien> suKien;

    for (int i = 0; i < n; i++) {
        long long a, b;
        int s, f;
        cin >> a >> b >> s >> f;

        dung[i] = b;
        loi[i] = a - b;
        suKien.push_back({s, i, true});
        suKien.push_back({f, i, false});
    }

    sort(suKien.begin(), suKien.end(), [](const SuKien &x, const SuKien &y) {
        return x.thoiGian < y.thoiGian;
    });

    set<pair<long long, int>> dangNgoi, dangCho;    // (hiệu, người)
    long long moiGiay = 0;                          // điểm của một đơn vị thời gian
    long long ketQua = 0;
    int truoc = 0;

    for (const SuKien &e : suKien) {
        ketQua += moiGiay * (e.thoiGian - truoc);
        truoc = e.thoiGian;

        pair<long long, int> nguoi = {loi[e.nguoi], e.nguoi};

        if (e.den) {
            moiGiay += dung[e.nguoi];
            if (nguoi.first <= 0) continue;

            dangNgoi.insert(nguoi);
            moiGiay += nguoi.first;

            // Thiếu ghế: người có hiệu nhỏ nhất phải đứng lên.
            if ((int)dangNgoi.size() > m) {
                auto nhoNhat = *dangNgoi.begin();

                dangNgoi.erase(nhoNhat);
                dangCho.insert(nhoNhat);
                moiGiay -= nhoNhat.first;
            }
        } else {
            moiGiay -= dung[e.nguoi];
            if (nguoi.first <= 0 || dangCho.erase(nguoi)) continue;

            dangNgoi.erase(nguoi);
            moiGiay -= nguoi.first;

            // Trống một ghế: người đang chờ có hiệu lớn nhất được ngồi.
            if (!dangCho.empty()) {
                auto lonNhat = *dangCho.rbegin();

                dangCho.erase(lonNhat);
                dangNgoi.insert(lonNhat);
                moiGiay += lonNhat.first;
            }
        }
    }

    cout << ketQua << endl;

    return 0;
}
