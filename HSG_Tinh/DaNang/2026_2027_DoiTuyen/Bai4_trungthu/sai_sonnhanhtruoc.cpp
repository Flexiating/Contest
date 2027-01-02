// Sai: luôn sơn đèn nhanh nhất trước, không để ý đèn khô lâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long T;
    cin >> n >> T;

    vector<pair<long long, long long>> den(n);
    for (auto &[son, kho] : den) cin >> son >> kho;

    sort(den.begin(), den.end());

    long long luc = 0;
    int dem = 0;

    for (auto [son, kho] : den) {
        if (luc + son + kho > T) continue;

        luc += son;
        dem++;
    }

    cout << dem << endl;

    return 0;
}
