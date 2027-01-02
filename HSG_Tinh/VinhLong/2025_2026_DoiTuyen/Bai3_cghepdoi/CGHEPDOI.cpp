// Ghép đôi - O(N^2 log N)
//
// Gộp các số bằng nhau: giá trị v xuất hiện dem[v] lần. Chọn trước S rồi chỉ dùng
// các cặp có tổng S hoặc S + 1 (khi K = 0 thì chỉ S).
//
// Xếp các cặp (u, v), u <= v, theo u tăng dần; cùng u thì cặp có v lớn hơn trước:
//     (u, S + 1 - u), (u, S - u), (u + 1, S - u), (u + 1, S - u - 1), ...
// Hai cặp liền nhau có chung một giá trị, nên các cặp tạo thành một đường thẳng.
// Đi từ ngoài vào trong, cặp ngoài cùng được ghép nhiều nhất có thể: giá trị ở đầu
// đường không còn cách dùng nào khác nên ghép hết là tốt nhất.

#include <bits/stdc++.h>
using namespace std;

struct Cap {
    long long tong;
    int u, v;      // chỉ số của hai giá trị, u <= v
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    map<long long, int> soLan;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        soLan[x]++;
    }

    vector<long long> giaTri;
    vector<int> dem;

    for (auto [x, c] : soLan) {
        giaTri.push_back(x);
        dem.push_back(c);
    }

    int soGiaTri = giaTri.size();
    vector<Cap> cap;

    for (int u = 0; u < soGiaTri; u++) {
        for (int v = u; v < soGiaTri; v++) cap.push_back({giaTri[u] + giaTri[v], u, v});
    }

    sort(cap.begin(), cap.end(), [](const Cap &x, const Cap &y) {
        return tie(x.tong, x.u) < tie(y.tong, y.u);
    });

    vector<int> conLai = dem;
    int totNhat = 0, soCap = cap.size();

    for (int dau = 0; dau < soCap;) {
        long long S = cap[dau].tong;

        int giua = dau;
        while (giua < soCap && cap[giua].tong == S) giua++;

        int cuoi = giua;
        while (cuoi < soCap && cap[cuoi].tong <= S + k) cuoi++;

        vector<Cap> duong(cuoi - dau);

        merge(cap.begin() + dau, cap.begin() + giua, cap.begin() + giua, cap.begin() + cuoi, duong.begin(),
              [](const Cap &x, const Cap &y) { return x.u != y.u ? x.u < y.u : x.v > y.v; });

        int soDoi = 0;

        for (const Cap &c : duong) {
            int ghep = (c.u == c.v ? conLai[c.u] / 2 : min(conLai[c.u], conLai[c.v]));

            soDoi += ghep;
            conLai[c.u] -= ghep;
            conLai[c.v] -= ghep;
        }

        for (const Cap &c : duong) {
            conLai[c.u] = dem[c.u];
            conLai[c.v] = dem[c.v];
        }

        totNhat = max(totNhat, soDoi);
        dau = giua;
    }

    cout << totNhat << endl;

    return 0;
}
