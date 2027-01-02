// Lời giải trâu: thử mọi thứ tự sơn. Đèn không kịp thì bỏ qua, không sơn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long T;
    cin >> n >> T;

    vector<pair<long long, long long>> den(n);
    for (auto &[son, kho] : den) cin >> son >> kho;

    sort(den.begin(), den.end());
    int dapAn = 0;

    do {
        long long luc = 0;
        int dem = 0;

        for (auto [son, kho] : den) {
            if (luc + son + kho > T) continue;

            luc += son;
            dem++;
        }

        dapAn = max(dapAn, dem);
    } while (next_permutation(den.begin(), den.end()));

    cout << dapAn << endl;

    return 0;
}
