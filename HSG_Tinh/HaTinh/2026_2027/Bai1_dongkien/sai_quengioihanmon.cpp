// Sai: quên điều kiện mỗi kiện không quá L món.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, l;
    cin >> n >> k >> l;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    long long thap = *max_element(a.begin(), a.end()), cao = accumulate(a.begin(), a.end(), 0LL);
    while (thap < cao) {
        long long giua = (thap + cao) / 2, tong = 0;
        int dem = 1;
        for (auto x : a) {
            if (tong + x > giua) dem++, tong = 0;
            tong += x;
        }
        if (dem <= k) cao = giua;
        else thap = giua + 1;
    }

    cout << thap << '\n';
    return 0;
}
