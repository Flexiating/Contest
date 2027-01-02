// Trâu theo đúng đề: thử mọi cách tách của từng số, chỉ dùng cho dãy rất nhỏ. Dùng để kiểm tra cách tham lam.

#include <bits/stdc++.h>
using namespace std;

vector<int> b;

// Số thao tác ít nhất khi các số từ vị trí i trở đi phải không nhỏ hơn cuoi.
int thu(int i, int cuoi) {
    if (i == (int)b.size()) return 0;
    int tot = 1e9;
    function<void(int, int, int)> tach = [&](int conLai, int truoc, int soPhan) {
        if (conLai == 0) {
            tot = min(tot, soPhan - 1 + thu(i + 1, truoc));
            return;
        }
        for (int x = truoc; x <= conLai; x++) tach(conLai - x, x, soPhan + 1);
    };
    tach(b[i], cuoi, 0);
    return tot;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int &x : a) cin >> x;
        long long kq = 0;
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) b.assign(a.begin() + l, a.begin() + r + 1), kq += thu(0, 1);
        cout << kq << '\n';
    }
    return 0;
}
