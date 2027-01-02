// Leo bậc - quy hoạch động với tổng dồn, O(n * L)
//
// Xét theo số bước dài đã dùng. Với mỗi bậc i:
//   - ngan[i]: số cách tới i mà bước cuối là bước 1 bậc (hoặc i = 0, chưa bước);
//   - dai[i]: số cách tới i mà bước cuối là bước dài.
//
// Từ bậc i - 1 luôn bước được 1 bậc. Bước dài chỉ bắt đầu từ trạng thái "ngan", nên
//     dai[i] = tổng ngan của lượt trước trên các bậc từ i - k tới i - 2,
// tính nhanh bằng tổng dồn. Các bậc hỏng có số cách bằng 0.

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, m, toiDa;
    cin >> n >> k >> m >> toiDa;

    vector<bool> hong(n + 1, false);

    for (int i = 0; i < m; i++) {
        int b;
        cin >> b;
        hong[b] = true;
    }

    // don[i + 1] = tổng ngan[0 .. i] của lượt trước (ít hơn một bước dài).
    vector<int> don(n + 2, 0);
    long long dapAn = 0;

    for (int buoc = 0; buoc <= toiDa; buoc++) {
        vector<int> ngan(n + 1, 0), dai(n + 1, 0);
        if (buoc == 0) ngan[0] = 1;

        for (int i = 1; i <= n; i++) {
            if (hong[i]) continue;

            ngan[i] = (ngan[i - 1] + dai[i - 1]) % MOD;

            int dau = max(0, i - k), cuoi = i - 2;
            if (dau <= cuoi) dai[i] = (don[cuoi + 1] - don[dau] + MOD) % MOD;
        }

        dapAn += ngan[n] + dai[n];

        for (int i = 0; i <= n; i++) don[i + 1] = (don[i] + ngan[i]) % MOD;
    }

    cout << dapAn % MOD << endl;

    return 0;
}
