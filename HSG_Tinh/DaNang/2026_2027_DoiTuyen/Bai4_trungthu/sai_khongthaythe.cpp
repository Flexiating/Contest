// Sai: xét theo hạn chót nhưng đèn không kịp thì bỏ luôn, không thay đèn đã nhận.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long T;
    cin >> n >> T;

    vector<pair<long long, long long>> den(n);

    for (auto &[han, son] : den) {
        long long kho;
        cin >> son >> kho;
        han = T - kho;
    }

    sort(den.begin(), den.end());

    long long luc = 0;
    int dem = 0;

    for (auto [han, son] : den) {
        if (luc + son > han) continue;

        luc += son;
        dem++;
    }

    cout << dem << endl;

    return 0;
}
