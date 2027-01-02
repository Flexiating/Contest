// Sai: chỉ nhảy về một phía trong cả lần luyện tập.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, dapAn = 0;
    cin >> n;

    vector<int> h(n);
    for (int &x : h) cin >> x;

    for (int luot = 0; luot < 2; luot++) {
        vector<int> nganXep;

        for (int i = n - 1; i >= 0; i--) {
            while (!nganXep.empty() && h[nganXep.back()] <= h[i]) nganXep.pop_back();
            nganXep.push_back(i);
            dapAn = max(dapAn, (int)nganXep.size());
        }

        reverse(h.begin(), h.end());
    }

    cout << dapAn << endl;

    return 0;
}
