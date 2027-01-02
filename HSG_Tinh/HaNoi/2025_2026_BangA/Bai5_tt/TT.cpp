// Thông tin - O(N)
//
// Gọi pa, pw là tổng tiền tố của A và W. Chọn đoạn i+1..j với:
//   - j - i chia hết cho K, tức là i và j cùng số dư khi chia cho K;
//   - pw[j] - pw[i] <= S;
//   - pa[j] - pa[i] lớn nhất, tức là pa[i] nhỏ nhất.
//
// Vì W không âm nên giới hạn dưới của i chỉ tăng theo j. Mỗi số dư giữ một
// hàng đợi đơn điệu, đầu hàng luôn là pa[i] nhỏ nhất còn dùng được.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    long long s;
    cin >> n >> k >> s;

    vector<long long> pa(n + 1, 0), pw(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> pa[i];
        pa[i] += pa[i - 1];
    }

    for (int i = 1; i <= n; i++) {
        cin >> pw[i];
        pw[i] += pw[i - 1];
    }

    vector<deque<int>> hang(k);

    bool coDoan = false;
    long long dapAn = 0;

    for (int j = 0; j <= n; j++) {
        deque<int> &q = hang[j % k];

        // Bỏ các đầu trái làm tổng W vượt quá S.
        while (!q.empty() && pw[j] - pw[q.front()] > s) q.pop_front();

        if (!q.empty()) {
            long long tong = pa[j] - pa[q.front()];

            if (!coDoan || tong > dapAn) dapAn = tong;
            coDoan = true;
        }

        while (!q.empty() && pa[q.back()] >= pa[j]) q.pop_back();
        q.push_back(j);
    }

    cout << dapAn << '\n';

    return 0;
}
