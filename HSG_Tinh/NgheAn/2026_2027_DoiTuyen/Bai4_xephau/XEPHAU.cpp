// Xếp hậu - nhớ lần xuất hiện cuối, O(n log n + q)
//
// Với mỗi quân hậu k, tìm quân hậu j < k gần nhất tấn công nó: cùng cột (x), cùng hàng (y),
// cùng đường chéo (x + y hoặc x - y). gan[r] là giá trị j lớn nhất qua mọi k <= r.
//
// Đoạn [l, r] hợp lệ khi không có cặp nào nằm trọn bên trong, tức là gan[r] < l.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    map<int, int> cuoi[4];
    vector<int> gan(n + 1, 0);

    for (int k = 1; k <= n; k++) {
        int x, y;
        cin >> x >> y;

        int khoa[4] = {x, y, x + y, x - y};
        gan[k] = gan[k - 1];

        for (int i = 0; i < 4; i++) {
            int &truoc = cuoi[i][khoa[i]];
            gan[k] = max(gan[k], truoc);
            truoc = k;
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << (gan[r] < l ? "Yes" : "No") << '\n';
    }

    return 0;
}
