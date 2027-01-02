// Đảo chiều cạnh - O(N^2)
//
// Trong đồ thị mà giữa hai đỉnh bất kì có đúng một cung, các đỉnh tốt là thành
// phần liên thông mạnh đứng đầu, và cỡ của nó tính được chỉ từ bậc ra.
// Xếp bậc ra giảm dần d_1 >= d_2 >= ... Gọi
//     thieu[t] = (t(t - 1)/2 + t(n - t)) - (d_1 + ... + d_t) >= 0.
// thieu[t] = 0 khi và chỉ khi t đỉnh đầu thắng mọi đỉnh còn lại. Số đỉnh tốt là
// t >= 1 nhỏ nhất có thieu[t] = 0.
//
// Đảo cung u -> v: bậc của u giảm 1, của v tăng 1. Để dãy vẫn được sắp xếp, coi u
// là đỉnh cuối và v là đỉnh đầu trong nhóm cùng bậc của mình.
//   - bac[u] <= bac[v]: thieu[t] giảm 1 với viTri(v) <= t < viTri(u). Đáp án
//     là t nhỏ nhất có thieu mới bằng 0.
//   - bac[u] = bac[v] + 1: hai đỉnh chỉ đổi bậc cho nhau, không có gì thay đổi.
//   - bac[u] >= bac[v] + 2: thieu[t] tăng 1 với viTri(u) <= t < viTri(v), nên
//     các số 0 trong khoảng đó mất đi.
// Mỗi cung được trả lời ngay nhờ bảng "số 0 kế tiếp" và "số 1 kế tiếp".

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p;
    cin >> n >> p;

    vector<string> canh(n);
    vector<int> bac(n);

    for (int i = 0; i < n; i++) {
        cin >> canh[i];
        bac[i] = count(canh[i].begin(), canh[i].end(), '+');
    }

    // Số đỉnh có từng bậc, rồi vị trí đầu và cuối của mỗi nhóm (đánh số từ 1).
    vector<int> dem(n, 0), viTriDau(n, 0), viTriCuoi(n, 0), thieu(n + 1, 0);
    for (int b : bac) dem[b]++;

    int viTri = 0;
    long long tong = 0;

    for (int b = n - 1; b >= 0; b--) {
        viTriDau[b] = viTri + 1;

        for (int i = 0; i < dem[b]; i++) {
            viTri++;
            tong += b;

            long long t = viTri;
            thieu[viTri] = t * (t - 1) / 2 + t * (n - t) - tong;
        }

        viTriCuoi[b] = viTri;
    }

    // ke0[t], ke1[t]: chỉ số nhỏ nhất từ t trở đi có thieu bằng 0, bằng 1.
    vector<int> ke0(n + 2, n + 1), ke1(n + 2, n + 1);

    for (int t = n; t >= 1; t--) {
        ke0[t] = (thieu[t] == 0 ? t : ke0[t + 1]);
        ke1[t] = (thieu[t] == 1 ? t : ke1[t + 1]);
    }

    int banDau = ke0[1];
    vector<int> soCach(n + 1, 0);

    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (canh[u][v] != '+') continue;

            int soTot = banDau;

            if (bac[u] <= bac[v]) {
                int t = ke1[viTriDau[bac[v]]];

                if (t < viTriCuoi[bac[u]]) soTot = min(soTot, t);
            } else if (bac[u] >= bac[v] + 2) {
                int dau = viTriCuoi[bac[u]], cuoi = viTriDau[bac[v]];

                if (banDau >= dau && banDau < cuoi) soTot = ke0[cuoi];
            }

            soCach[soTot]++;
        }
    }

    cout << banDau << '\n';

    int tu = (p == 1 ? 1 : banDau + 1);

    for (int i = tu; i <= n; i++) cout << soCach[i] << " \n"[i == n];

    return 0;
}
