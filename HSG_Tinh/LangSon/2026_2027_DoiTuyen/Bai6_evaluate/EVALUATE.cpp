// Đánh giá vị trí - tách hai trục và tổng cộng dồn, O((N + Q) log N)
//
// Khoảng cách Manhattan là tổng của hai phần độc lập theo x và theo y. Với mỗi trục, sắp xếp các tọa độ rồi tính tổng cộng dồn.
// Với vị trí t có c tọa độ không lớn hơn t, tổng khoảng cách là (c * t - tổng c số đầu) + (tổng các số còn lại - (N - c) * t).

#include <bits/stdc++.h>
using namespace std;

struct Truc {
    vector<long long> toaDo, congDon;

    void chuanBi() {
        sort(toaDo.begin(), toaDo.end());

        congDon.assign(toaDo.size() + 1, 0);
        for (size_t i = 0; i < toaDo.size(); i++) congDon[i + 1] = congDon[i] + toaDo[i];
    }

    long long tongKhoangCach(long long t) const {
        long long n = toaDo.size();
        long long c = upper_bound(toaDo.begin(), toaDo.end(), t) - toaDo.begin();

        return (c * t - congDon[c]) + (congDon[n] - congDon[c] - (n - c) * t);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    Truc x, y;
    x.toaDo.resize(n);
    y.toaDo.resize(n);
    for (int i = 0; i < n; i++) cin >> x.toaDo[i] >> y.toaDo[i];

    x.chuanBi();
    y.chuanBi();

    while (q--) {
        long long u, v;
        cin >> u >> v;
        cout << x.tongKhoangCach(u) + y.tongKhoangCach(v) << '\n';
    }

    return 0;
}
