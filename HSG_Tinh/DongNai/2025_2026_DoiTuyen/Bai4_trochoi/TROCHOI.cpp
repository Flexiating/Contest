// Trò chơi kẹo - quy hoạch động, O(N * M)
//
// Sau mỗi ngày chỉ cần biết số giỏ rỗng đang giữ và hôm nay có lấy giỏ hay không. Với
// cùng trạng thái thì càng nhiều kẹo càng tốt, nên lưu số kẹo nhiều nhất:
//     lay[j]:    đang giữ j giỏ và hôm nay vừa lấy giỏ;
//     khac[j]:   đang giữ j giỏ và hôm nay trả giỏ hoặc không làm gì.

#include <bits/stdc++.h>
using namespace std;

const int KHONG_THE = -1'000'000'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, c;
    cin >> n >> m >> c;

    vector<int> lay(m + 1, KHONG_THE), khac(m + 1, KHONG_THE);
    khac[0] = 0;

    while (n--) {
        int x;
        cin >> x;

        vector<int> layMoi(m + 1, KHONG_THE), khacMoi(m + 1, KHONG_THE);

        for (int j = 0; j <= m; j++) {
            int nhieuNhat = max(lay[j], khac[j]);
            if (nhieuNhat < 0) continue;

            // Không làm gì.
            khacMoi[j] = max(khacMoi[j], nhieuNhat);

            // Trả một giỏ.
            if (j > 0 && nhieuNhat >= c) khacMoi[j - 1] = max(khacMoi[j - 1], nhieuNhat - c);

            // Lấy giỏ: đang không giữ giỏ nào, hoặc hôm qua vừa lấy và còn giữ được thêm.
            int truoc = (j == 0 ? nhieuNhat : lay[j]);
            if (j < m && truoc >= 0) layMoi[j + 1] = max(layMoi[j + 1], truoc + x);
        }

        lay = layMoi;
        khac = khacMoi;
    }

    cout << max(lay[0], khac[0]) << endl;

    return 0;
}
