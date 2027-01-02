// Domino - quy hoạch động với kĩ thuật Aliens, O(N log N)
//
// Các bức tường chia dãy thành D + 1 đoạn độc lập. Trong một đoạn bắt đầu ở l, quân i đổ trước hoặc
// đúng giây T khi có j (l <= j <= i) mà t_j + (i - j) <= T, tức là i <= j + T - t_j.
// Gọi p_i là vị trí j lớn nhất không quá i như vậy (0 nếu không có). Quân i đổ khi l <= p_i.
//
// Chi phí của đoạn [l, r] là số i trong đoạn có p_i >= l. Hàm chi phí này thoả mãn bất đẳng thức
// tứ giác, nên số quân đổ ít nhất là hàm lồi theo số đoạn. Ta phạt mỗi đoạn thêm một lượng phat,
// bỏ ràng buộc về số đoạn, rồi tìm kiếm nhị phân theo phat.
//
// Với phat cố định: f[r] = min theo l của f[l-1] + phat + chiphi(l, r). Khi r tăng thêm 1, mọi l <= p_r
// được cộng 1. Nếu l < l' mà giá trị của l không nhỏ hơn giá trị của l' thì l không bao giờ tốt
// hơn nữa. Vì vậy chỉ giữ các ứng viên có giá trị tăng ngặt theo l, lưu hiệu giữa hai ứng viên
// liền nhau. Ứng viên bị bỏ thì nối với ứng viên đứng trước bằng DSU.

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll DON_VI = 1LL << 22;    // giá trị = số quân đổ * DON_VI + số đoạn

int n, D, T;
vector<int> p;            // p[i] như trên
vector<int> goc;          // DSU: ứng viên còn giữ gần nhất có chỉ số không lớn hơn
vector<int> sau, truoc;   // danh sách liên kết các ứng viên
vector<ll> hieu;          // giá trị của ứng viên trừ giá trị của ứng viên đứng trước

int timGoc(int x) {
    while (goc[x] != x) {
        goc[x] = goc[goc[x]];
        x = goc[x];
    }

    return x;
}

// Trả về (chi phí đã cộng phạt) * DON_VI + số đoạn ít nhất
ll giai(ll phat) {
    for (int i = 0; i <= n + 1; i++) goc[i] = i;

    // Vị trí 0 là lính canh đứng trước mọi ứng viên
    sau[0] = 0;
    int cuoi = 0;
    ll giaTriCuoi = 0;
    ll f = 0;

    for (int r = 1; r <= n; r++) {
        // Thêm ứng viên l = r
        ll moi = f + phat * DON_VI + 1;

        while (cuoi != 0 && giaTriCuoi >= moi) {
            giaTriCuoi -= hieu[cuoi];
            goc[cuoi] = truoc[cuoi];
            cuoi = truoc[cuoi];
        }

        if (cuoi == 0) giaTriCuoi = 0;

        hieu[r] = moi - giaTriCuoi;
        truoc[r] = cuoi;
        sau[cuoi] = r;
        sau[r] = 0;
        cuoi = r;
        giaTriCuoi = moi;

        // Cộng một quân đổ cho mọi ứng viên l <= p[r]
        int x = p[r] == 0 ? 0 : timGoc(p[r]);

        if (x != 0) {
            hieu[sau[0]] += DON_VI;

            if (x == cuoi) {
                giaTriCuoi += DON_VI;
            } else {
                int y = sau[x];
                hieu[y] -= DON_VI;

                // x không còn nhỏ hơn ứng viên y đứng sau thì bỏ x
                while (x != 0 && hieu[y] <= 0) {
                    hieu[y] += hieu[x];
                    goc[x] = truoc[x];
                    truoc[y] = truoc[x];
                    sau[truoc[x]] = y;
                    x = truoc[x];
                }
            }
        }

        f = hieu[sau[0]];
    }

    return f;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> D >> T;

    vector<int> t(n + 1);
    for (int i = 1; i <= n; i++) cin >> t[i];

    // Ngăn xếp các quân tự đổ, tầm với tính từ đáy lên giảm dần
    p.assign(n + 1, 0);
    vector<pair<int, ll>> nganXep;    // (vị trí, tầm với)

    for (int i = 1; i <= n; i++) {
        if (t[i] <= T) {
            ll tam = (ll)i + T - t[i];

            while (!nganXep.empty() && nganXep.back().second <= tam) nganXep.pop_back();
            nganXep.push_back({i, tam});
        }

        while (!nganXep.empty() && nganXep.back().second < i) nganXep.pop_back();
        if (!nganXep.empty()) p[i] = nganXep.back().first;
    }

    goc.resize(n + 2);
    sau.resize(n + 2);
    truoc.resize(n + 2);
    hieu.resize(n + 2);

    int soDoan = D + 1;
    ll thap = 0, cao = n;    // phạt nhỏ nhất để số đoạn không quá soDoan

    while (thap < cao) {
        ll giua = (thap + cao) / 2;

        if (giai(giua) % DON_VI <= soDoan) {
            cao = giua;
        } else {
            thap = giua + 1;
        }
    }

    cout << giai(thap) / DON_VI - thap * soDoan << endl;

    return 0;
}
