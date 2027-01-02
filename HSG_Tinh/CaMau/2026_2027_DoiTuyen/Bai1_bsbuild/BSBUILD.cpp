// Xây dựng dãy đẹp - O((N + M) log M)
//
// Duyệt các vị trí từ trái sang. Khi số thao tác đang phủ vị trí i lớn hơn a_i
// thì phải bỏ bớt; nên bỏ thao tác kết thúc xa nhất, vì các vị trí bên trái đã
// ổn và thao tác đó còn ảnh hưởng nhiều nhất tới bên phải.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    int m;
    cin >> m;

    vector<vector<int>> batDau(n + 1);   // mút phải của các thao tác bắt đầu ở i
    vector<int> ketThuc(n + 1, 0);       // số thao tác còn giữ kết thúc ở i

    while (m--) {
        int l, r;
        cin >> l >> r;
        batDau[l].push_back(r);
    }

    priority_queue<int> dangPhu;   // mút phải của các thao tác còn giữ
    int soPhu = 0, daBo = 0;

    for (int i = 1; i <= n; i++) {
        for (int r : batDau[i]) {
            dangPhu.push(r);
            ketThuc[r]++;
            soPhu++;
        }

        while (soPhu > a[i]) {
            int r = dangPhu.top();
            dangPhu.pop();

            ketThuc[r]--;
            soPhu--;
            daBo++;
        }

        soPhu -= ketThuc[i];
    }

    cout << daBo << '\n';

    return 0;
}
