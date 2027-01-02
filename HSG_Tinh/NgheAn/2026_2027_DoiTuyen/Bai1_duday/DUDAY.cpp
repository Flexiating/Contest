// Đu dây - quy hoạch động và ngăn xếp đơn điệu, O(N log N)
//
// Từ toà nhà i, gọi P là toà nhà cao hơn hẳn gần nhất bên phải. Mọi toà nhà khác bên phải mà
// An nhảy tới được đều cao hơn P và cũng nhảy tới được từ P, nên ghé P trước không bao giờ
// thiệt. Bên trái cũng vậy. Vậy từ i chỉ cần xét hai toà nhà cao hơn gần nhất ở hai bên.
//
// f[i] là số toà nhà nhiều nhất khi bắt đầu từ i. Tính theo thứ tự độ cao giảm dần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> h(n + 1);
    for (int i = 1; i <= n; i++) cin >> h[i];

    // trai[i], phai[i]: toà nhà cao hơn hẳn gần nhất ở mỗi bên, 0 nếu không có.
    vector<int> trai(n + 1, 0), phai(n + 1, 0), nganXep;

    for (int i = 1; i <= n; i++) {
        while (!nganXep.empty() && h[nganXep.back()] < h[i]) {
            phai[nganXep.back()] = i;
            nganXep.pop_back();
        }

        nganXep.push_back(i);
    }

    nganXep.clear();

    for (int i = n; i >= 1; i--) {
        while (!nganXep.empty() && h[nganXep.back()] < h[i]) {
            trai[nganXep.back()] = i;
            nganXep.pop_back();
        }

        nganXep.push_back(i);
    }

    vector<int> thuTu(n);
    iota(thuTu.begin(), thuTu.end(), 1);
    sort(thuTu.begin(), thuTu.end(), [&](int a, int b) { return h[a] > h[b]; });

    vector<int> f(n + 1, 0);
    for (int i : thuTu) f[i] = 1 + max(f[trai[i]], f[phai[i]]);

    cout << *max_element(f.begin(), f.end()) << endl;

    return 0;
}
