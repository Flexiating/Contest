// Nâng cấp thành phố - lưu giá trị nhỏ nhất bằng multiset, O((N + M) log N)
//
// Gọi w là giá trị nhỏ nhất trong mọi thành phố. Đường đi từ u tới v có hai loại:
//   - đi thẳng, tốn a_u * a_v;
//   - đi vòng, khi đó đoạn đầu tốn ít nhất a_u * w, đoạn cuối tốn ít nhất w * a_v, tổng ít nhất w * (a_u + a_v).
//
// Nếu thành phố có giá trị w khác u và v thì đi vòng qua nó đạt đúng w * (a_u + a_v). Nếu thành phố đó là u hoặc v thì
// w * (a_u + a_v) >= a_u * a_v, nên đi thẳng là tốt nhất. Cả hai trường hợp, đáp án đều là
//   min(a_u * a_v, w * (a_u + a_v)).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> a(n + 1);
    multiset<long long> giaTri;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        giaTri.insert(a[i]);
    }

    while (m--) {
        int loai;
        cin >> loai;

        if (loai == 1) {
            int u;
            long long k;
            cin >> u >> k;

            giaTri.erase(giaTri.find(a[u]));
            a[u] = k;
            giaTri.insert(k);
        } else {
            int u, v;
            cin >> u >> v;

            if (u == v) {
                cout << 0 << '\n';
            } else {
                long long w = *giaTri.begin();
                cout << min(a[u] * a[v], w * (a[u] + a[v])) << '\n';
            }
        }
    }

    return 0;
}
