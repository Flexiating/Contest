// Dãy con - O(N)
//
// Gọi S[i] là tổng i số đầu. Đoạn kết thúc ở i có độ dài từ U tới V có tổng
// S[i] - S[j] với i - V <= j <= i - U. Cần S[j] nhỏ nhất trong cửa sổ đó, giữ
// bằng hàng đợi đơn điệu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, u, v;
    cin >> n >> u >> v;

    vector<long long> tong(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> tong[i];
        tong[i] += tong[i - 1];
    }

    deque<int> hang;   // các j ứng viên, tong[j] tăng dần
    long long dapAn = LLONG_MIN;

    for (int i = u; i <= n; i++) {
        int moi = i - u;

        while (!hang.empty() && tong[hang.back()] >= tong[moi]) hang.pop_back();
        hang.push_back(moi);

        if (hang.front() < i - v) hang.pop_front();

        dapAn = max(dapAn, tong[i] - tong[hang.front()]);
    }

    cout << dapAn << '\n';

    return 0;
}
