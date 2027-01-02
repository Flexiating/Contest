// Tiếp sức - nhảy lũy thừa của 2, O((n + q) log k)
//
// Xử lí đồng thời mọi câu hỏi theo từng bit của k. Ở bit b, dich[i] và khach[i] là trạm tới và số khách đón được khi đi đúng
// 2^b chuyến từ trạm i. Câu hỏi nào có bit b bằng 1 thì đi thêm 2^b chuyến. Sau đó ghép hai lần để được bảng của bit tiếp theo,
// nên chỉ cần nhớ một bảng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> dich(n + 1);
    vector<long long> khach(n + 1);
    for (int i = 1; i <= n; i++) cin >> dich[i];
    for (int i = 1; i <= n; i++) cin >> khach[i];

    vector<int> u(q), k(q);
    vector<long long> tong(q, 0);
    for (int i = 0; i < q; i++) cin >> u[i] >> k[i];

    for (int b = 0; b < 30; b++) {
        for (int i = 0; i < q; i++) {
            if (k[i] >> b & 1) {
                tong[i] += khach[u[i]];
                u[i] = dich[u[i]];
            }
        }

        vector<int> dichMoi(n + 1);
        vector<long long> khachMoi(n + 1);
        for (int i = 1; i <= n; i++) {
            dichMoi[i] = dich[dich[i]];
            khachMoi[i] = khach[i] + khach[dich[i]];
        }
        swap(dich, dichMoi);
        swap(khach, khachMoi);
    }

    for (int i = 0; i < q; i++) cout << u[i] << ' ' << tong[i] << '\n';

    return 0;
}
