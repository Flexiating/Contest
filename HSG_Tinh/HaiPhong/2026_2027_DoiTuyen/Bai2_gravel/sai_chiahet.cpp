// Sai: bắt buộc chia hết mọi viên sỏi cho hai người, trong khi được phép để thừa.

#include <bits/stdc++.h>
using namespace std;

const int NUA = 150000;

int main() {
    int n;
    cin >> n;

    vector<pair<int, int>> soi(n);    // (giá trị, trọng lượng)
    for (auto &[v, w] : soi) cin >> w;
    for (auto &[v, w] : soi) cin >> v;

    int tong = 0;
    for (auto [v, w] : soi) tong += w;

    sort(soi.begin(), soi.end());

    static bitset<NUA + 1> duoc;
    duoc[0] = true;

    int dapAn = 0;

    for (auto [v, w] : soi) {
        if (w <= NUA) duoc |= duoc << w;

        if (tong % 2 == 0 && duoc[tong / 2]) {
            dapAn = soi.back().first - v;
            break;
        }
    }

    cout << dapAn << endl;

    return 0;
}
