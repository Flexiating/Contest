// Lồng cá - phủ đồ thị bằng ít đường đi nhất, cặp ghép trên đồ thị hai phía
//
// Mỗi robot đi một đường, mỗi lồng thuộc đúng một đường. Nếu dùng được e cầu thì n lồng
// tạo thành n - e đường. Trong các cầu được dùng, mỗi lồng có nhiều nhất một cầu đi ra
// và một cầu đi vào, nên các cầu đó là một cặp ghép giữa "lồng rời đi" và "lồng đi tới".
// Kết quả là n trừ cỡ của cặp ghép lớn nhất.

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> ke;
vector<int> nguon;       // nguon[v]: lồng đi sang v, -1 nếu chưa có
vector<int> luotXet;

bool ghep(int u, int luot) {
    for (int v : ke[u]) {
        if (luotXet[v] == luot) continue;
        luotXet[v] = luot;

        // v còn trống, hoặc lồng đang đi sang v tìm được nơi khác.
        if (nguon[v] == -1 || ghep(nguon[v], luot)) {
            nguon[v] = u;
            return true;
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    ke.resize(n);
    nguon.assign(n, -1);
    luotXet.assign(n, -1);

    for (auto &ds : ke) {
        int k;
        cin >> k;

        ds.resize(k);
        for (int &v : ds) cin >> v;
    }

    int soRobot = n;

    for (int u = 0; u < n; u++) {
        if (ghep(u, u)) soRobot--;
    }

    cout << soRobot << endl;

    return 0;
}
