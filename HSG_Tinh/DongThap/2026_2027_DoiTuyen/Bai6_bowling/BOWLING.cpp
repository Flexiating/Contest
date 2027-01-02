// Bóng bowling - O(N log(độ chính xác))
//
// Tìm nhị phân bán kính R. Ki có tâm cách điểm ném một đoạn d:
//   - nếu d <= R + r thì bóng chạm ki ngay từ đầu, hướng nào cũng được;
//   - nếu không, tâm bóng phải đi qua cách tâm ki không quá R + r, tức là góc giữa
//     hướng ném và hướng tới ki không quá asin((R + r) / d), nhỏ hơn 90 độ.
// Mỗi ki cho một khoảng góc; cần một góc thuộc mọi khoảng.
//
// Lấy hướng tới một ki làm gốc 0. Khoảng của ki này nằm trong (-90, 90) độ, mọi
// khoảng khác khi đưa tâm về (-180, 180] không vòng lại tới vùng đó lần thứ hai.
// Vì vậy chỉ cần so mút trái lớn nhất với mút phải nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<double> x(n), y(n), r(n), d(n), goc(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i] >> r[i];

    double x0, y0;
    cin >> x0 >> y0;

    double cao = 0;   // R đủ lớn để chạm mọi ki ngay từ đầu

    for (int i = 0; i < n; i++) {
        d[i] = hypot(x[i] - x0, y[i] - y0);
        goc[i] = atan2(y[i] - y0, x[i] - x0);

        cao = max(cao, d[i] - r[i]);
    }

    const double PI = acos(-1.0);

    auto duoc = [&](double R) {
        int moc = -1;
        double trai = -PI, phai = PI;

        for (int i = 0; i < n; i++) {
            if (d[i] <= R + r[i]) continue;
            if (moc == -1) moc = i;

            double lech = goc[i] - goc[moc];
            if (lech > PI) lech -= 2 * PI;
            if (lech <= -PI) lech += 2 * PI;

            double rong = asin((R + r[i]) / d[i]);

            trai = max(trai, lech - rong);
            phai = min(phai, lech + rong);

            if (trai > phai) return false;
        }

        return true;
    };

    double thap = 0;

    if (duoc(0)) {
        cao = 0;
    }

    for (int lan = 0; lan < 60 && cao - thap > 1e-6; lan++) {
        double giua = (thap + cao) / 2;

        if (duoc(giua)) cao = giua;
        else            thap = giua;
    }

    cout << fixed << setprecision(7) << cao << '\n';

    return 0;
}
