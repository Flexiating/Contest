// Bó hoa - quy hoạch động và ngăn xếp đơn điệu, O(nk)
//
// f[j][i] là tổng độ đẹp lớn nhất khi chia i bông đầu thành j bó:
//   f[j][i] = max theo p < i của f[j - 1][p] + min(a[p + 1..i]).
//
// Khi thêm bông i, các vị trí p có cùng giá trị min(a[p + 1..i]) được gom thành một khối trong
// ngăn xếp. Mỗi khối lưu:
//   - giá trị nhỏ nhất của khối;
//   - f[j - 1][p] lớn nhất trong khối;
//   - kết quả tốt nhất tính từ đáy ngăn xếp tới khối đó.

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 1e18;

struct Khoi {
    long long nhoNhat;
    long long truoc;
    long long totNhat;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<long long> f(n + 1, -VO_CUNG);
    f[0] = 0;

    vector<Khoi> nganXep;

    for (int j = 1; j <= k; j++) {
        vector<long long> g(n + 1, -VO_CUNG);
        nganXep.clear();

        for (int i = 1; i <= n; i++) {
            long long truoc = f[i - 1];

            while (!nganXep.empty() && nganXep.back().nhoNhat >= a[i]) {
                truoc = max(truoc, nganXep.back().truoc);
                nganXep.pop_back();
            }

            long long tot = truoc + a[i];
            if (!nganXep.empty()) tot = max(tot, nganXep.back().totNhat);

            nganXep.push_back({a[i], truoc, tot});

            if (i >= j) g[i] = tot;
        }

        f = g;
    }

    cout << f[n] << endl;

    return 0;
}
