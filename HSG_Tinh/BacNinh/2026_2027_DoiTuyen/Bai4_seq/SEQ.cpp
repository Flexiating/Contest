// Dãy đặc biệt - tham lam và nhảy lũy thừa của 2, O((n + q) log n)
//
// Tích các số bằng bội chung nhỏ nhất của chúng khi và chỉ khi các số nguyên tố cùng nhau từng đôi, tức là không có ước
// nguyên tố nào xuất hiện ở hai số.
//
// Từ vị trí i, đoạn đặc biệt dài nhất kết thúc ngay trước vị trí tiep[i]. Tính tiep từ phải sang trái: tiep[i] là giá trị
// nhỏ nhất của tiep[i + 1] và vị trí tiếp theo có chung ước nguyên tố với a_i.
//
// Luôn lấy đoạn dài nhất thì số đoạn ít nhất. Bảng nhảy[b][i] cho vị trí sau 2^b đoạn.

#include <bits/stdc++.h>
using namespace std;

const int MAX_A = 100000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> uocNhoNhat(MAX_A + 1, 0);
    for (int i = 2; i <= MAX_A; i++) {
        if (uocNhoNhat[i]) continue;
        for (int j = i; j <= MAX_A; j += i) if (!uocNhoNhat[j]) uocNhoNhat[j] = i;
    }

    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    int soMuc = 1;
    while ((1 << soMuc) <= n) soMuc++;

    vector<vector<int>> nhay(soMuc, vector<int>(n + 2, n + 1));
    vector<int> lanGap(MAX_A + 1, n + 1);

    for (int i = n; i >= 1; i--) {
        nhay[0][i] = nhay[0][i + 1];

        int x = a[i];
        while (x > 1) {
            int p = uocNhoNhat[x];
            while (x % p == 0) x /= p;

            nhay[0][i] = min(nhay[0][i], lanGap[p]);
            lanGap[p] = i;
        }
    }

    for (int b = 1; b < soMuc; b++) {
        for (int i = 1; i <= n + 1; i++) nhay[b][i] = nhay[b - 1][nhay[b - 1][i]];
    }

    while (q--) {
        int l, r;
        cin >> l >> r;

        int soDoan = 1;
        for (int b = soMuc - 1; b >= 0; b--) {
            if (nhay[b][l] <= r) {
                l = nhay[b][l];
                soDoan += 1 << b;
            }
        }

        cout << soDoan << '\n';
    }

    return 0;
}
