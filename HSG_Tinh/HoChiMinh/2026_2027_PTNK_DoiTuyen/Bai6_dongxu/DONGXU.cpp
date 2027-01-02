// Đồng xu - O((N + Q * log(tổng)) * log N)
//
// Nếu mọi số tiền từ 1 tới s đều trả được thì nhìn tổng S của các đồng xu có giá
// trị không quá s + 1 trong đoạn: mọi số tiền tới S đều trả được. Lặp lại tới khi
// S không tăng; đáp án là S + 1. Cứ hai lần lặp thì s ít nhất gấp đôi.
//
// Tổng các giá trị không quá x trong đoạn [l, r] lấy bằng cây phân đoạn bền vững
// theo thứ hạng của giá trị: lấy bản r trừ bản l - 1.

#include <bits/stdc++.h>
using namespace std;

struct Nut {
    int trai, phai;
    long long tong;
};

vector<Nut> cay(1, {0, 0, 0});

int them(int cu, int l, int r, int p, int x) {
    int nut = cay.size();
    cay.push_back(cay[cu]);
    cay[nut].tong += x;

    if (l < r) {
        int giua = (l + r) / 2;

        if (p <= giua) {
            int con = them(cay[cu].trai, l, giua, p, x);
            cay[nut].trai = con;
        } else {
            int con = them(cay[cu].phai, giua + 1, r, p, x);
            cay[nut].phai = con;
        }
    }

    return nut;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> x(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i];

    vector<int> giaTri(x.begin() + 1, x.end());
    sort(giaTri.begin(), giaTri.end());
    giaTri.erase(unique(giaTri.begin(), giaTri.end()), giaTri.end());

    int m = giaTri.size();
    vector<int> ban(n + 1, 0);
    cay.reserve(20 * n);

    for (int i = 1; i <= n; i++) {
        int p = lower_bound(giaTri.begin(), giaTri.end(), x[i]) - giaTri.begin();
        ban[i] = them(ban[i - 1], 0, m - 1, p, x[i]);
    }

    while (q--) {
        int l, r;
        cin >> l >> r;

        long long s = 0;   // mọi số tiền từ 1 tới s đều trả được

        while (true) {
            // Tổng các giá trị có thứ hạng nhỏ hơn can.
            int can = upper_bound(giaTri.begin(), giaTri.end(), s + 1) - giaTri.begin();
            int a = ban[l - 1], b = ban[r], lo = 0, hi = m - 1;
            long long moi = 0;

            if (can == m) {
                moi = cay[b].tong - cay[a].tong;
            } else {
                while (lo < hi) {
                    int giua = (lo + hi) / 2;

                    if (can <= giua) {
                        a = cay[a].trai;
                        b = cay[b].trai;
                        hi = giua;
                    } else {
                        moi += cay[cay[b].trai].tong - cay[cay[a].trai].tong;
                        a = cay[a].phai;
                        b = cay[b].phai;
                        lo = giua + 1;
                    }
                }
            }

            if (moi == s) break;
            s = moi;
        }

        cout << s + 1 << '\n';
    }

    return 0;
}
