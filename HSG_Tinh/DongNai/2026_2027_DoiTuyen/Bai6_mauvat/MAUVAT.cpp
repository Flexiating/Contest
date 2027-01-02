// Thu thập mẫu vật - O(N^2 * M)
//
// Mỗi chặng đường lấy được nhiều nhất một mẫu, mỗi mẫu lấy một lần. Nối chặng i
// với mẫu j nếu Nova kịp ghé. Đáp án là cặp ghép lớn nhất của đồ thị hai phía.
//
// Điều kiện căn(a) + căn(b) <= 2 * căn(c), với a, b, c là bình phương khoảng
// cách, được kiểm tra bằng số nguyên. Bình phương hai vế:
//     2 * căn(a * b) <= 4c - a - b,
// tức là 4c - a - b >= 0 và 4ab <= (4c - a - b)^2.

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> mauGan;   // các mẫu lấy được ở từng chặng
vector<int> changCua;         // chặng đang giữ mẫu j, -1 nếu chưa có
vector<bool> daXet;

bool timMau(int chang) {
    for (int j : mauGan[chang]) {
        if (daXet[j]) continue;
        daXet[j] = true;

        if (changCua[j] == -1 || timMau(changCua[j])) {
            changCua[j] = chang;
            return true;
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<pair<long long, long long>> tram(n), mau(m);
    for (auto &[x, y] : tram) cin >> x >> y;
    for (auto &[x, y] : mau) cin >> x >> y;

    auto binhPhuong = [](pair<long long, long long> p, pair<long long, long long> q) {
        long long dx = p.first - q.first, dy = p.second - q.second;
        return dx * dx + dy * dy;
    };

    mauGan.resize(n - 1);
    changCua.assign(m, -1);

    for (int i = 0; i + 1 < n; i++) {
        long long c = binhPhuong(tram[i], tram[i + 1]);

        for (int j = 0; j < m; j++) {
            long long a = binhPhuong(tram[i], mau[j]);
            long long b = binhPhuong(mau[j], tram[i + 1]);
            long long du = 4 * c - a - b;

            if (du >= 0 && 4 * a * b <= du * du) mauGan[i].push_back(j);
        }
    }

    int dapAn = 0;

    for (int i = 0; i + 1 < n; i++) {
        daXet.assign(m, false);
        if (timMau(i)) dapAn++;
    }

    cout << dapAn << '\n';

    return 0;
}
