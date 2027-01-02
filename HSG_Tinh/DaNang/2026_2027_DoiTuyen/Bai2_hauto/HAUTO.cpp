// Đếm hậu tố - sắp xâu, cây tiền tố trên xâu đảo ngược, cây Fenwick, O(L log L)
//
// Sắp các xâu theo thứ tự từ điển. Các xâu có tiền tố p nằm liền nhau trong đoạn [l, r].
//
// Đưa các xâu đảo ngược vào một cây tiền tố. Hậu tố độ dài k của xâu i ứng với đỉnh ở
// độ sâu k trên đường đi của xâu i, nên hai hậu tố giống nhau khi cùng một đỉnh.
//
// Trả lời các truy vấn theo k tăng dần. Với mỗi k chỉ giữ các xâu có độ dài >= k. Tổng số
// xâu được giữ qua mọi k bằng tổng độ dài L. Việc còn lại là đếm số đỉnh khác nhau trong
// một đoạn: duyệt đoạn theo đầu phải, cây Fenwick chỉ đánh dấu lần xuất hiện cuối của mỗi
// đỉnh.

#include <bits/stdc++.h>
using namespace std;

struct TruyVan {
    int l, r, id;
};

int n, q;
vector<string> s;
vector<int> cay;

void cong(int viTri, int giaTri) {
    for (viTri++; viTri < (int)cay.size(); viTri += viTri & -viTri) cay[viTri] += giaTri;
}

// Tổng các vị trí 0 .. viTri - 1.
int tong(int viTri) {
    int kq = 0;

    for (; viTri > 0; viTri -= viTri & -viTri) kq += cay[viTri];

    return kq;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;

    s.resize(n);
    size_t tongDai = 0, daiNhat = 0;

    for (string &x : s) {
        cin >> x;
        tongDai += x.size();
        daiNhat = max(daiNhat, x.size());
    }

    sort(s.begin(), s.end());

    // Gom truy vấn theo k.
    vector<vector<TruyVan>> theoK(daiNhat + 1);
    vector<int> dapAn(q, 0);

    for (int id = 0; id < q; id++) {
        string p;
        int k;
        cin >> p >> k;

        if (k > (int)daiNhat) continue;

        int l = lower_bound(s.begin(), s.end(), p) - s.begin();

        // Xâu đầu tiên lớn hơn mọi xâu có tiền tố p.
        int r = partition_point(s.begin() + l, s.end(),
                                [&](const string &x) { return x.compare(0, p.size(), p) == 0; }) -
                s.begin();

        if (l < r) theoK[k].push_back({l, r, id});
    }

    vector<array<int, 26>> con(tongDai + 1);
    con[0].fill(0);
    int soDinh = 1;

    vector<int> dinh(n, 0);    // đỉnh của hậu tố độ dài k của từng xâu
    vector<int> lanCuoi(tongDai + 1, -1);

    vector<int> conLai(n);
    iota(conLai.begin(), conLai.end(), 0);

    for (int k = 1; k <= (int)daiNhat; k++) {
        vector<int> tiep;

        for (int i : conLai) {
            if ((int)s[i].size() < k) continue;

            int chu = s[i][s[i].size() - k] - 'a';
            int &v = con[dinh[i]][chu];

            if (v == 0) {
                v = soDinh;
                con[soDinh++].fill(0);
            }

            dinh[i] = v;
            tiep.push_back(i);
        }

        conLai = tiep;

        vector<TruyVan> &ds = theoK[k];
        if (ds.empty()) continue;

        // Đổi đoạn xâu thành đoạn trong danh sách các xâu đủ dài.
        for (TruyVan &t : ds) {
            t.l = lower_bound(conLai.begin(), conLai.end(), t.l) - conLai.begin();
            t.r = lower_bound(conLai.begin(), conLai.end(), t.r) - conLai.begin();
        }

        sort(ds.begin(), ds.end(), [](const TruyVan &a, const TruyVan &b) { return a.r < b.r; });

        cay.assign(conLai.size() + 1, 0);
        int daXet = 0;

        for (const TruyVan &t : ds) {
            for (; daXet < t.r; daXet++) {
                int v = dinh[conLai[daXet]];

                if (lanCuoi[v] >= 0) cong(lanCuoi[v], -1);

                lanCuoi[v] = daXet;
                cong(daXet, 1);
            }

            dapAn[t.id] = tong(t.r) - tong(t.l);
        }
    }

    for (int x : dapAn) cout << x << '\n';

    return 0;
}
