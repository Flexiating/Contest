// Đồ thị sắc màu - O(Q)
//
// Với mỗi màu c, giữ số cạnh màu c và số đỉnh xấu, tức là đỉnh có từ hai cạnh màu
// c trở lên. Màu c đẹp khi không có đỉnh xấu nào. Một thao tác chỉ làm đổi một
// màu và hai đỉnh, nên bỏ phần đóng góp cũ của màu đó, sửa, rồi cộng phần mới.

#include <bits/stdc++.h>
using namespace std;

const int MAX_MAU = 100'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> soCanh(MAX_MAU + 1, 0), soDinhXau(MAX_MAU + 1, 0);
    unordered_map<long long, int> bac;   // số cạnh màu c ở đỉnh v
    bac.reserve(4 * q);

    long long tong = 0;

    while (q--) {
        char loai;
        int v, u, c;
        cin >> loai >> v >> u >> c;

        if (soDinhXau[c] == 0) tong -= soCanh[c];

        for (long long dinh : {v, u}) {
            int &b = bac[dinh * (MAX_MAU + 1) + c];

            if (loai == '+') {
                b++;
                if (b == 2) soDinhXau[c]++;
            } else {
                b--;
                if (b == 1) soDinhXau[c]--;
            }
        }

        soCanh[c] += (loai == '+' ? 1 : -1);

        if (soDinhXau[c] == 0) tong += soCanh[c];

        cout << tong << '\n';
    }

    return 0;
}
