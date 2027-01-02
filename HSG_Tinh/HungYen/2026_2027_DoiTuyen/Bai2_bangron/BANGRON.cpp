// Treo băng rôn - quy hoạch động với mặt nạ chẵn lẻ và hàng đợi đơn điệu, O(27 * n)
//
// Gọi P_i là mặt nạ 26 bit ghi tính chẵn lẻ của số lần xuất hiện từng chữ cái trong i kí tự đầu. Đoạn từ j + 1 tới i hợp lệ
// với dấu s khi P_i xor P_j bằng mặt nạ của s: một bit duy nhất, hoặc 0 với dấu RỖNG.
//
// Với mỗi vị trí j, chỉ cần nhớ số đoạn ít nhất và dấu của đoạn cuối, cộng thêm số đoạn ít nhất trong các cách có dấu cuối
// khác dấu đó. Từ hai cặp này suy ra được, với mọi dấu s, số đoạn ít nhất khi đoạn cuối không mang dấu s.
//
// Tại i, với mỗi dấu s cần giá trị nhỏ nhất đó trên các j trong [i - R, i - L] có P_j = P_i xor s. Mỗi cặp (giá trị P, dấu s)
// có một hàng đợi đơn điệu riêng.

#include <bits/stdc++.h>
using namespace std;

const int SO_DAU = 27;
const int VO_CUNG = 1000000000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, l, r;
    string s;
    cin >> n >> l >> r >> s;

    vector<int> p(n + 1, 0);
    for (int i = 0; i < n; i++) p[i + 1] = p[i] ^ (1 << (s[i] - 'a'));

    // Nén các giá trị P.
    vector<int> giaTri = p;
    sort(giaTri.begin(), giaTri.end());
    giaTri.erase(unique(giaTri.begin(), giaTri.end()), giaTri.end());

    int soGiaTri = giaTri.size();
    auto tim = [&](int x) {
        auto it = lower_bound(giaTri.begin(), giaTri.end(), x);
        return it != giaTri.end() && *it == x ? int(it - giaTri.begin()) : -1;
    };

    // ke[g][d]: chỉ số của giá trị P khác giá trị thứ g đúng dấu d, hoặc -1.
    vector<array<int, SO_DAU>> ke(soGiaTri);
    for (int g = 0; g < soGiaTri; g++) {
        for (int d = 0; d < SO_DAU; d++) ke[g][d] = tim(giaTri[g] ^ (d < 26 ? 1 << d : 0));
    }

    vector<int> chiSo(n + 1), batDau(soGiaTri + 1, 0);
    for (int i = 0; i <= n; i++) {
        chiSo[i] = tim(p[i]);
        batDau[chiSo[i] + 1]++;
    }
    for (int g = 0; g < soGiaTri; g++) batDau[g + 1] += batDau[g];

    // Các hàng đợi của giá trị g nằm trong các ô từ batDau[g] tới trước batDau[g + 1].
    vector<vector<int>> hang(SO_DAU, vector<int>(n + 1));
    vector<array<int, SO_DAU>> dau(soGiaTri), cuoi(soGiaTri);
    for (int g = 0; g < soGiaTri; g++) {
        dau[g].fill(batDau[g]);
        cuoi[g].fill(batDau[g]);
    }

    vector<int> tot1(n + 1, VO_CUNG), dauTot(n + 1, -1), tot2(n + 1, VO_CUNG);
    tot1[0] = tot2[0] = 0;

    // Số đoạn ít nhất của j kí tự đầu khi đoạn cuối không mang dấu d.
    auto tranhDau = [&](int j, int d) { return dauTot[j] == d ? tot2[j] : tot1[j]; };

    for (int i = 1; i <= n; i++) {
        if (i >= l) {
            int j = i - l, g = chiSo[j];

            for (int d = 0; d < SO_DAU; d++) {
                int x = tranhDau(j, d);
                if (x == VO_CUNG) continue;

                int &c = cuoi[g][d];
                while (c > dau[g][d] && tranhDau(hang[d][c - 1], d) >= x) c--;
                hang[d][c++] = j;
            }
        }

        for (int d = 0; d < SO_DAU; d++) {
            int g = ke[chiSo[i]][d];
            if (g < 0) continue;

            int &h = dau[g][d];
            while (h < cuoi[g][d] && hang[d][h] < i - r) h++;
            if (h == cuoi[g][d]) continue;

            int x = tranhDau(hang[d][h], d) + 1;
            if (x < tot1[i]) {
                tot2[i] = tot1[i];
                tot1[i] = x;
                dauTot[i] = d;
            } else {
                tot2[i] = min(tot2[i], x);
            }
        }
    }

    cout << (tot1[n] == VO_CUNG ? -1 : tot1[n]) << '\n';

    return 0;
}
