// An ninh - bán kính đối xứng và cây chỉ số nhị phân, O((n + q) log n)
//
// Đếm theo tâm. Gọi le[i] là số xâu đối xứng độ dài lẻ có tâm i, chan[i] là số xâu đối xứng độ
// dài chẵn có tâm nằm giữa i và i + 1. Khi chỉ xét đoạn [u, v]:
//   - tâm ở nửa trái bị chặn bởi đầu u: có min(banKinh[i], i - u + 1) xâu;
//   - tâm ở nửa phải bị chặn bởi đầu v, giống nửa trái nếu đọc xâu từ phải sang.
//
// Vậy chỉ cần giải bài nửa trái, rồi làm lại với xâu đảo ngược. Xét u giảm dần: tâm i không bị
// chặn khi i - banKinh[i] + 1 >= u, khi đó đóng góp banKinh[i], ngược lại đóng góp i - u + 1.

#include <bits/stdc++.h>
using namespace std;

struct CayTong {
    vector<long long> t;
    CayTong(int n) : t(n + 2, 0) {}

    void cong(int i, long long x) {
        for (; i < (int)t.size(); i += i & -i) t[i] += x;
    }

    long long tong(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

// Tính le (lech = 0) hoặc chan (lech = 1) bằng thuật toán Manacher. Xâu đánh số từ 1.
vector<int> banKinh(const string &s, int lech) {
    int n = s.size() - 2;
    vector<int> r(n + 2, 0);
    int trai = 1, phai = 0;    // xâu đối xứng vươn xa nhất về bên phải đã biết

    for (int i = 1; i <= n; i++) {
        int k = 0;

        if (i + lech <= phai) {
            int doiXung = trai + phai - i - lech;
            k = min(r[doiXung], phai - i - lech + 1);
        } else {
            k = lech ? 0 : 1;
        }

        while (i - k >= 1 && i + k + lech <= n && s[i - k] == s[i + k + lech]) k++;

        r[i] = k;

        if (i + k - 1 + lech > phai) {
            trai = i - k + 1;
            phai = i + k - 1 + lech;
        }
    }

    return r;
}

struct CauHoi {
    int dau, cuoi, id;    // tổng min(banKinh[i], i - dau + 1) với dau <= i <= cuoi
};

void congNuaTrai(const vector<int> &r, vector<CauHoi> ds, vector<long long> &dapAn) {
    int n = r.size() - 2;

    vector<vector<int>> theoDau(n + 2);    // các tâm i có i - r[i] + 1 = chỉ số
    for (int i = 1; i <= n; i++) theoDau[i - r[i] + 1].push_back(i);

    sort(ds.begin(), ds.end(), [](const CauHoi &a, const CauHoi &b) { return a.dau > b.dau; });

    CayTong soTam(n), tongTam(n), tongBanKinh(n);    // chỉ gồm các tâm không bị chặn
    int dang = n + 2;

    for (const CauHoi &c : ds) {
        while (dang > c.dau) {
            dang--;

            for (int i : theoDau[dang]) {
                soTam.cong(i, 1);
                tongTam.cong(i, i);
                tongBanKinh.cong(i, r[i]);
            }
        }

        if (c.cuoi < c.dau) continue;

        auto doan = [&](const CayTong &t) { return t.tong(c.cuoi) - t.tong(c.dau - 1); };

        long long so = c.cuoi - c.dau + 1;
        long long biChan = so * (so + 1) / 2;    // tổng i - dau + 1 nếu mọi tâm đều bị chặn
        long long khongChan = doan(tongTam) - doan(soTam) * (c.dau - 1);

        dapAn[c.id] += biChan - khongChan + doan(tongBanKinh);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int q;
    cin >> s >> q;

    int n = s.size();
    string xuoi = "#" + s + "$";
    reverse(s.begin(), s.end());
    string nguoc = "#" + s + "$";

    vector<CauHoi> xuoiLe, xuoiChan, nguocLe, nguocChan;

    for (int i = 0; i < q; i++) {
        int u, v;
        cin >> u >> v;

        int giua = (u + v) / 2;              // tâm lẻ: nửa trái tới hết giua
        int giuaChan = (u + v - 1) / 2;      // tâm chẵn: nửa trái tới hết giuaChan
        int dauNguoc = n + 1 - v;

        xuoiLe.push_back({u, giua, i});
        xuoiChan.push_back({u, giuaChan, i});
        nguocLe.push_back({dauNguoc, n - giua, i});
        nguocChan.push_back({dauNguoc, n - giuaChan - 1, i});
    }

    vector<long long> dapAn(q, 0);

    congNuaTrai(banKinh(xuoi, 0), xuoiLe, dapAn);
    congNuaTrai(banKinh(xuoi, 1), xuoiChan, dapAn);
    congNuaTrai(banKinh(nguoc, 0), nguocLe, dapAn);
    congNuaTrai(banKinh(nguoc, 1), nguocChan, dapAn);

    for (long long x : dapAn) cout << x << '\n';

    return 0;
}
