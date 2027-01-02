// Trạm cứu hoả - O(N log D)
//
// Đồi i nhìn thấy một đoạn liên tiếp: từ đồi gần nhất bên trái có độ cao >= h_i
// tới đồi gần nhất bên phải có độ cao >= h_i (kể cả hai đồi đó).
//
// Tìm nhị phân thời gian D. Với D cố định, trạm ở i bảo vệ được phần của đoạn trên
// nằm trong khoảng cách D, cũng là một đoạn chứa i. Cần phủ cả dãy bằng ít đoạn
// nhất: luôn chọn đoạn bắt đầu không muộn hơn vị trí chưa phủ đầu tiên và kéo dài
// xa nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> h(n + 1);
    for (int i = 1; i <= n; i++) cin >> h[i];

    vector<long long> toaDo(n + 1, 0);

    for (int i = 2; i <= n; i++) {
        long long t;
        cin >> t;
        toaDo[i] = toaDo[i - 1] + t;
    }

    vector<int> nhinTrai(n + 1), nhinPhai(n + 1), nganXep;

    for (int i = 1; i <= n; i++) {
        while (!nganXep.empty() && h[nganXep.back()] < h[i]) nganXep.pop_back();

        nhinTrai[i] = nganXep.empty() ? 1 : nganXep.back();
        nganXep.push_back(i);
    }

    nganXep.clear();

    for (int i = n; i >= 1; i--) {
        while (!nganXep.empty() && h[nganXep.back()] < h[i]) nganXep.pop_back();

        nhinPhai[i] = nganXep.empty() ? n : nganXep.back();
        nganXep.push_back(i);
    }

    vector<int> xaNhat(n + 2);

    auto soTram = [&](long long d) {
        // xaNhat[l]: mút phải xa nhất của các đoạn có mút trái là l.
        fill(xaNhat.begin(), xaNhat.end(), 0);

        int trai = 1, phai = 1;

        for (int i = 1; i <= n; i++) {
            while (toaDo[i] - toaDo[trai] > d) trai++;
            while (phai < n && toaDo[phai + 1] - toaDo[i] <= d) phai++;

            int l = max(trai, nhinTrai[i]), r = min(phai, nhinPhai[i]);
            xaNhat[l] = max(xaNhat[l], r);
        }

        int dem = 0, daPhu = 0, toi = 0;

        for (int l = 1; l <= n; l++) {
            toi = max(toi, xaNhat[l]);

            if (l > daPhu) {   // đồi l chưa được phủ, phải đặt thêm một trạm
                daPhu = toi;
                dem++;
            }
        }

        return dem;
    };

    long long thap = 0, cao = toaDo[n];

    if (soTram(cao) > k) {
        cout << -1 << '\n';
        return 0;
    }

    while (thap < cao) {
        long long giua = (thap + cao) / 2;

        if (soTram(giua) <= k) cao = giua;
        else                   thap = giua + 1;
    }

    cout << thap << '\n';

    return 0;
}
