// Trạm quan trắc - quy hoạch động, O(K * N^2)
//
// Sắp các trạm theo vị trí. Một đoạn kè bảo vệ các trạm liên tiếp i..j, nên kéo từ
// trạm i tới trạm j là đủ. Đoạn này làm được nếu số đá của các trạm i..j không ít hơn
// x_j - x_i.
//
// f[k][j]: lượng dữ liệu lớn nhất khi chỉ xét j trạm đầu và dùng nhiều nhất k đoạn.

#include <bits/stdc++.h>
using namespace std;

struct Tram {
    long long x, duLieu, da;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, soDoan;
    cin >> n >> soDoan;

    vector<Tram> tram(n + 1);
    for (int i = 1; i <= n; i++) cin >> tram[i].x >> tram[i].duLieu >> tram[i].da;

    sort(tram.begin() + 1, tram.end(), [](const Tram &a, const Tram &b) { return a.x < b.x; });

    vector<long long> tongDuLieu(n + 1, 0), tongDa(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        tongDuLieu[i] = tongDuLieu[i - 1] + tram[i].duLieu;
        tongDa[i] = tongDa[i - 1] + tram[i].da;
    }

    vector<long long> truoc(n + 1, 0);

    for (int k = 1; k <= soDoan; k++) {
        vector<long long> f(n + 1, 0);

        for (int j = 1; j <= n; j++) {
            f[j] = f[j - 1];    // trạm j không được bảo vệ

            for (int i = 1; i <= j; i++) {
                if (tongDa[j] - tongDa[i - 1] >= tram[j].x - tram[i].x) {
                    f[j] = max(f[j], truoc[i - 1] + tongDuLieu[j] - tongDuLieu[i - 1]);
                }
            }
        }

        truoc = f;
    }

    cout << truoc[n] << endl;

    return 0;
}
