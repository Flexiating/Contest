// SAI: không kiểm tra có kí tự thừa để thay hay không.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int k, x;
    string s;
    cin >> k >> x >> s;

    int n = s.size(), tot = n + 1, trai = 0;
    vector<int> c(26, 0);

    auto lamDuoc = [&]() {
        int du = 0, gan = 0;

        for (int v : c) {
            du += v >= x;
            gan += v == x - 1;
        }

        return du >= k || (du == k - 1 && gan > 0);
    };

    for (int phai = 0; phai < n; phai++) {
        c[s[phai] - 'a']++;

        while (trai <= phai && lamDuoc()) {
            tot = min(tot, phai - trai + 1);
            c[s[trai++] - 'a']--;
        }
    }

    cout << (tot > n ? -1 : tot) << '\n';
}
