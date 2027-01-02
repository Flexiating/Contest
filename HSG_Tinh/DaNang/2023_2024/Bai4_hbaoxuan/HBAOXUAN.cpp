// Hội báo xuân - quy hoạch động với cây Fenwick, O(m log n)
//
// f[x]: chi phí nhỏ nhất để canh trọn đoạn [0, x], người canh cuối về lúc x. f[0] = 0.
//
// Xét các vệ sĩ theo giờ về t tăng dần. Vệ sĩ (s, t, c) nối được vào mọi x với s <= x, nên
// f[t] = min(f[x] với x >= s) + c. Cây Fenwick giữ giá trị nhỏ nhất của các x từ s trở đi.

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 1e18;

int n, m;
vector<long long> cay;

// Đánh số ngược để "từ s trở đi" thành một đoạn đầu của cây.
void capNhat(int x, long long giaTri) {
    for (int i = n - x + 1; i <= n + 1; i += i & -i) cay[i] = min(cay[i], giaTri);
}

long long nhoNhatTu(int x) {
    long long kq = VO_CUNG;

    for (int i = n - x + 1; i > 0; i -= i & -i) kq = min(kq, cay[i]);

    return kq;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    vector<array<int, 3>> veSi(m);    // (giờ về, giờ đến, chi phí)
    for (auto &[t, s, c] : veSi) cin >> s >> t >> c;

    sort(veSi.begin(), veSi.end());

    cay.assign(n + 2, VO_CUNG);
    capNhat(0, 0);

    for (auto [t, s, c] : veSi) {
        long long truoc = nhoNhatTu(s);
        if (truoc < VO_CUNG) capNhat(t, truoc + c);
    }

    cout << nhoNhatTu(n) << endl;

    return 0;
}
