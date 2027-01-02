// Xếp khối màu - đường đi Euler trên đồ thị 4 đỉnh, O(N + 2^6)
//
// Coi mỗi màu là một đỉnh, mỗi khối là một cạnh nối hai màu ở hai đầu. Một dãy khối hợp lệ là một đường đi qua mỗi cạnh
// được chọn đúng một lần. Các cạnh được chọn xếp được thành đường đi như thế khi chúng liên thông và có không quá 2 đỉnh bậc
// lẻ.
//
// Với mỗi cặp màu khác nhau (có 6 cặp), bỏ đi hai cạnh cùng cặp không đổi tính chẵn lẻ của các bậc, nên chỉ cần xét không
// bỏ cạnh nào hoặc bỏ cạnh rẻ nhất. Khối có hai đầu cùng màu thì luôn nên dùng. Thử cả 2^6 cách bỏ; với mỗi cách, xét
// từng thành phần liên thông, thành phần nào có không quá 2 đỉnh bậc lẻ thì lấy tổng giá trị của nó.

#include <bits/stdc++.h>
using namespace std;

const int SO_MAU = 4;

long long giaiMotBo() {
    int n;
    cin >> n;

    long long tongKhuyen[SO_MAU] = {};
    long long tong[SO_MAU][SO_MAU] = {};
    int soCanh[SO_MAU][SO_MAU] = {}, nhoNhat[SO_MAU][SO_MAU] = {};

    for (int i = 0; i < n; i++) {
        int c1, giaTri, c2;
        cin >> c1 >> giaTri >> c2;
        c1--, c2--;

        if (c1 == c2) {
            tongKhuyen[c1] += giaTri;
            continue;
        }

        if (c1 > c2) swap(c1, c2);

        if (soCanh[c1][c2] == 0 || giaTri < nhoNhat[c1][c2]) nhoNhat[c1][c2] = giaTri;
        soCanh[c1][c2]++;
        tong[c1][c2] += giaTri;
    }

    vector<pair<int, int>> cap;
    for (int u = 0; u < SO_MAU; u++) {
        for (int v = u + 1; v < SO_MAU; v++) cap.push_back({u, v});
    }

    long long ketQua = 0;

    for (int bo = 0; bo < (1 << cap.size()); bo++) {
        int nhom[SO_MAU], bac[SO_MAU] = {};
        long long giaTriNhom[SO_MAU] = {};
        bool hopLe = true;

        iota(nhom, nhom + SO_MAU, 0);

        // Nối các màu còn ít nhất một cạnh.
        for (size_t i = 0; i < cap.size(); i++) {
            auto [u, v] = cap[i];
            int con = soCanh[u][v] - (bo >> i & 1);

            if (con < 0) hopLe = false;
            if (con <= 0) continue;

            bac[u] += con;
            bac[v] += con;

            int cu = nhom[v], moi = nhom[u];
            for (int &x : nhom) if (x == cu) x = moi;
        }

        if (!hopLe) continue;

        int soLe[SO_MAU] = {};
        for (int u = 0; u < SO_MAU; u++) {
            giaTriNhom[nhom[u]] += tongKhuyen[u];
            soLe[nhom[u]] += bac[u] % 2;
        }

        for (size_t i = 0; i < cap.size(); i++) {
            auto [u, v] = cap[i];
            bool boCanh = bo >> i & 1;

            if (soCanh[u][v] > boCanh) giaTriNhom[nhom[u]] += tong[u][v] - (boCanh ? nhoNhat[u][v] : 0);
        }

        for (int g = 0; g < SO_MAU; g++) {
            if (soLe[g] <= 2) ketQua = max(ketQua, giaTriNhom[g]);
        }
    }

    return ketQua;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) cout << giaiMotBo() << '\n';

    return 0;
}
