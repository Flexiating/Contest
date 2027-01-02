// Lời giải trâu: với mỗi câu hỏi, duyệt đoạn trên a và kiểm tra vị trí trên b.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1), viTri(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        viTri[x] = i;
    }

    while (q--) {
        int x, y, u, v, dem = 0;
        cin >> x >> y >> u >> v;

        for (int i = x; i <= y; i++)
            if (viTri[a[i]] >= u && viTri[a[i]] <= v) dem++;

        cout << dem << '\n';
    }

    return 0;
}
