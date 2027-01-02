// Dãy không giảm - mảng hiệu và cây Fenwick, O((n + q) log n)
//
// Sửa dãy về không giảm với lượng tăng ít nhất nghĩa là thay mỗi a_i bằng max(a_1, ..., a_i).
//
// Xét mảng hiệu d_i = a_i - a_{i-1}. Sự kiện loại 1 chỉ đổi d_L và d_{R+1}. Khi sửa dãy, nếu d_i < 0 thì
// a_i được nâng lên bằng a_{i-1}: d_i thành 0 và phần "nợ" -d_i trừ vào d_{i+1}; nếu d_{i+1} lại âm
// thì tiếp tục đẩy nợ sang phải.
//
// Mỗi lần đẩy nợ qua một hiệu dương thì hiệu đó thành 0, trừ lần cuối. Mỗi sự kiện loại 1 chỉ tạo ra
// nhiều nhất hai hiệu khác 0, nên tổng số bước là O(n + q). Tập các vị trí có hiệu khác 0 được lưu
// trong set để nhảy nhanh.
//
// Tổng a_1 + ... + a_i = (i + 1) * (d_1 + ... + d_i) - (1 * d_1 + ... + i * d_i), tính bằng hai cây Fenwick.

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n;
vector<ll> d;
vector<array<ll, 2>> fenwick;
set<int> khacKhong;

// Cộng x vào d[i]
void congHieu(int i, ll x) {
    if (i > n || x == 0) return;

    if (d[i] == 0) khacKhong.insert(i);
    d[i] += x;
    if (d[i] == 0) khacKhong.erase(i);

    for (int j = i; j <= n; j += j & -j) {
        fenwick[j][0] += x;
        fenwick[j][1] += x * i;
    }
}

ll tongDau(int i) {
    ll tongHieu = 0, tongTich = 0;

    for (int j = i; j > 0; j -= j & -j) {
        tongHieu += fenwick[j][0];
        tongTich += fenwick[j][1];
    }

    return tongHieu * (i + 1) - tongTich;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> n >> t;

    d.assign(n + 2, 0);
    fenwick.assign(n + 1, {0, 0});

    ll truoc = 0;

    for (int i = 1; i <= n; i++) {
        ll a;
        cin >> a;
        congHieu(i, a - truoc);
        truoc = a;
    }

    vector<int> choXet;    // các vị trí có thể đang có hiệu âm

    int q;
    cin >> q;

    while (q--) {
        int loai;
        cin >> loai;

        if (loai == 1) {
            int l, r;
            ll x;
            cin >> l >> r >> x;

            congHieu(l, x);
            congHieu(r + 1, -x);
            choXet.push_back(l);
            choXet.push_back(r + 1);
        } else if (loai == 2) {
            sort(choXet.begin(), choXet.end());

            for (int i : choXet) {
                if (i <= 1 || i > n || d[i] >= 0) continue;

                ll no = -d[i];
                congHieu(i, no);

                while (no > 0) {
                    auto it = khacKhong.upper_bound(i);
                    if (it == khacKhong.end()) break;

                    int j = *it;
                    ll tra = d[j] < 0 ? d[j] : min(no, d[j]);

                    congHieu(j, -tra);
                    no -= tra;
                    i = j;
                }
            }

            choXet.clear();
        } else {
            int l, r;
            cin >> l >> r;

            cout << tongDau(r) - tongDau(l - 1) << '\n';
        }
    }

    return 0;
}
