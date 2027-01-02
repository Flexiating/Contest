// Xử lí công việc - quy hoạch động với ngăn xếp đơn điệu và cây phân đoạn, O(n k log n)
//
// Gọi f[c][j] là chi phí nhỏ nhất khi chia j công việc đầu thành c nhóm:
//   f[c][j] = min theo i < j của f[c - 1][i] + max(a_{i+1..j}) + max(b_{i+1..j}).
//
// Với mỗi c, cho j tăng dần và giữ trong cây phân đoạn, tại vị trí i, giá trị của biểu thức bên phải. Khi thêm công việc j,
// giá trị max(a_{i+1..j}) chỉ đổi trên các đoạn bị lấy ra khỏi ngăn xếp đơn điệu, mỗi đoạn ứng với một phép cộng trên đoạn.
// Mỗi công việc vào và ra ngăn xếp không quá một lần, nên số phép cộng là O(n).

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 1e18;

int n, k, la;
vector<long long> nho, cong;

// Cộng giá trị x vào các vị trí từ l tới r.
void congDoan(int nut, int l, int r, int tu, int den, long long x) {
    if (den < l || r < tu) return;

    if (tu <= l && r <= den) {
        nho[nut] += x;
        cong[nut] += x;
        return;
    }

    int giua = (l + r) / 2;
    congDoan(2 * nut, l, giua, tu, den, x);
    congDoan(2 * nut + 1, giua + 1, r, tu, den, x);

    nho[nut] = min(nho[2 * nut], nho[2 * nut + 1]) + cong[nut];
}

void dung(int nut, int l, int r, const vector<long long> &f) {
    cong[nut] = 0;

    if (l == r) {
        nho[nut] = f[l];
        return;
    }

    int giua = (l + r) / 2;
    dung(2 * nut, l, giua, f);
    dung(2 * nut + 1, giua + 1, r, f);

    nho[nut] = min(nho[2 * nut], nho[2 * nut + 1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;

    vector<long long> gioiHan[2];
    for (auto &a : gioiHan) {
        a.resize(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];
    }

    nho.resize(4 * n + 4);
    cong.resize(4 * n + 4);

    vector<long long> f(n + 1, VO_CUNG);
    f[0] = 0;

    for (int nhom = 1; nhom <= k; nhom++) {
        dung(1, 0, n, f);

        // Phần tử (dau, max): các vị trí i từ dau tới trước phần tử kế tiếp có cùng giá trị max.
        vector<pair<int, long long>> nganXep[2];
        vector<long long> moi(n + 1, VO_CUNG);

        for (int j = 1; j <= n; j++) {
            for (int loai = 0; loai < 2; loai++) {
                auto &xep = nganXep[loai];
                long long x = gioiHan[loai][j];

                // Vị trí i = j - 1 chưa có công việc nào trong nhóm, coi như max bằng 0.
                int dau = j - 1, cuoi = j - 1;
                congDoan(1, 0, n, dau, cuoi, x);

                while (!xep.empty() && xep.back().second <= x) {
                    cuoi = dau - 1;
                    dau = xep.back().first;
                    congDoan(1, 0, n, dau, cuoi, x - xep.back().second);
                    xep.pop_back();
                }

                xep.push_back({dau, x});
            }

            // Các vị trí i >= j chưa được cộng gì; chặn chúng bằng cách chỉ lấy khi j đã vượt qua.
            moi[j] = VO_CUNG;
            int nut = 1, l = 0, r = n;
            long long themVao = 0;

            while (true) {
                if (r <= j - 1) {
                    moi[j] = min(moi[j], nho[nut] + themVao);
                    break;
                }

                int giua = (l + r) / 2;
                themVao += cong[nut];

                if (j - 1 <= giua) {
                    nut = 2 * nut;
                    r = giua;
                } else {
                    moi[j] = min(moi[j], nho[2 * nut] + themVao);
                    nut = 2 * nut + 1;
                    l = giua + 1;
                }
            }
        }

        f = moi;
    }

    cout << f[n] << '\n';

    return 0;
}
