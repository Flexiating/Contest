// San lấp mặt bằng - O((N + M) log^2)
//
// Giữ các đoạn lô đất liên tiếp đã có độ cao 0. Khi lô x về 0, đoạn bên
// trái [a, x-1] và đoạn bên phải [x+1, b] nhập lại thành [a, b]. Các nhà
// đầu tư vừa được thoả mãn là những người có a <= L <= x <= R <= b.
//
// Đếm bằng cách duyệt phía ngắn hơn:
//   - phía trái ngắn: với mỗi L trong [a, x], đếm R trong [x, b];
//   - phía phải ngắn: với mỗi R trong [x, b], đếm L trong [a, x].
// Mỗi lô bị duyệt O(log N) lần vì đoạn chứa nó lớn lên ít nhất gấp đôi.

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

int n, m, q, theta;
int h[N];
int dauDoan[N], cuoiDoan[N];   // chỉ đúng ở hai đầu của mỗi đoạn số 0
vector<int> theoL[N], theoR[N];

int demTrong(const vector<int> &v, int u, int w) {
    return upper_bound(v.begin(), v.end(), w) - lower_bound(v.begin(), v.end(), u);
}

// Lô x vừa về 0. Trả về số nhà đầu tư vừa được thoả mãn.
int moLo(int x) {
    int a = (x > 1 && h[x - 1] == 0 && dauDoan[x - 1] > 0 ? dauDoan[x - 1] : x);
    int b = (x < n && h[x + 1] == 0 && cuoiDoan[x + 1] > 0 ? cuoiDoan[x + 1] : x);

    dauDoan[x] = cuoiDoan[x] = x;
    cuoiDoan[a] = b;
    dauDoan[b] = a;

    int them = 0;

    if (x - a < b - x) {
        for (int l = a; l <= x; l++) them += demTrong(theoL[l], x, b);
    } else {
        for (int r = x; r <= b; r++) them += demTrong(theoR[r], a, x);
    }

    return them;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> q >> theta;

    for (int i = 1; i <= n; i++) cin >> h[i];

    for (int i = 0; i < m; i++) {
        int l, r;
        cin >> l >> r;

        theoL[l].push_back(r);
        theoR[r].push_back(l);
    }

    for (int i = 1; i <= n; i++) {
        sort(theoL[i].begin(), theoL[i].end());
        sort(theoR[i].begin(), theoR[i].end());
    }

    int dapAn = 0;

    // Các lô bằng 0 từ đầu được mở lần lượt từ trái sang. Lô bên phải chưa
    // mở có cuoiDoan = 0 nên chưa bị nhập vào.
    for (int i = 1; i <= n; i++) {
        if (h[i] == 0) dapAn += moLo(i);
    }

    while (q--) {
        long long y;
        cin >> y;

        int x = (theta == 0 ? y : (y + dapAn) % n + 1);

        h[x]--;

        if (h[x] == 0) dapAn += moLo(x);

        cout << dapAn << '\n';
    }

    return 0;
}
