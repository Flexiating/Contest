// Sai: luôn dồn tiền nâng núi chặn j, không thử nâng các núi cao hơn ở phía trước.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> h(n + 1);
    for (int i = 1; i <= n; i++) cin >> h[i];

    int q;
    long long k;
    cin >> q >> k;

    vector<array<long long, 3>> nganXep = {{LLONG_MAX, 0, 0}};
    vector<long long> nguong(n + 1, 0);
    long long tongH = 0;

    for (int j = 1; j <= n; j++) {
        tongH += h[j];
        while (nganXep.size() > 1 && nganXep.back()[0] <= h[j]) nganXep.pop_back();

        long long tongCao = nganXep.back()[2] + (j - nganXep.back()[1]) * h[j];

        int trai = 0, phai = nganXep.size();
        while (phai - trai > 1) {
            int giua = (trai + phai) / 2;
            (nganXep[giua][0] < h[j] + k ? phai : trai) = giua;
        }

        long long loi = (h[j] + k) * (j - nganXep[trai][1]) - (tongCao - nganXep[trai][2]) - k;

        nganXep.push_back({h[j], j, tongCao});
        nguong[j] = max(nguong[j - 1], tongCao - tongH + loi);
    }

    nguong[1] = 0;

    for (int i = 0; i < q; i++) {
        long long w;
        cin >> w;
        cout << lower_bound(nguong.begin() + 1, nguong.end(), w) - nguong.begin() - 1 << " \n"[i == q - 1];
    }

    return 0;
}
