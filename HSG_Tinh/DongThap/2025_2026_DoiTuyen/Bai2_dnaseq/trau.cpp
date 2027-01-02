// Lời giải trâu: thử cả 2^n xâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<string> mau(k);
    for (string &s : mau) cin >> s;

    if (n > 25) return 1;

    int dem = 0;

    for (int mat = 0; mat < (1 << n); mat++) {
        string s;
        for (int i = 0; i < n; i++) s += char('0' + (mat >> i & 1));

        bool tot = true;
        for (const string &p : mau) tot = tot && s.find(p) == string::npos;

        dem += tot;
    }

    cout << dem % 111'539'786 << endl;

    return 0;
}
