// Lợi nhuận - tổng dồn và quy hoạch động, O(n)
//
// Gọi p là mảng tổng dồn. Đoạn (j, i] có độ dài chia hết cho 3 khi i và j cùng số dư khi chia 3.
//   - truoc[i]: đoạn hợp lệ tốt nhất nằm trong i lô đầu;
//   - sau[i]: đoạn hợp lệ tốt nhất nằm trong các lô từ i + 1 tới n.
// Kết quả là max của truoc[i] + sau[i].

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> p(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        p[i] += p[i - 1];
    }

    const long long AM_VO_CUNG = LLONG_MIN / 4;
    vector<long long> truoc(n + 1, AM_VO_CUNG), sau(n + 1, AM_VO_CUNG);

    // nho[r]: tổng dồn nhỏ nhất ở các vị trí có số dư r, cách vị trí đang xét ít nhất 3.
    vector<long long> nho(3, LLONG_MAX / 4);

    for (int i = 3; i <= n; i++) {
        nho[i % 3] = min(nho[i % 3], p[i - 3]);
        truoc[i] = max(truoc[i - 1], p[i] - nho[i % 3]);
    }

    vector<long long> lon(3, AM_VO_CUNG);

    for (int i = n - 3; i >= 0; i--) {
        lon[i % 3] = max(lon[i % 3], p[i + 3]);
        sau[i] = max(sau[i + 1], lon[i % 3] - p[i]);
    }

    long long dapAn = LLONG_MIN;
    for (int i = 3; i + 3 <= n; i++) dapAn = max(dapAn, truoc[i] + sau[i]);

    cout << dapAn << endl;

    return 0;
}
