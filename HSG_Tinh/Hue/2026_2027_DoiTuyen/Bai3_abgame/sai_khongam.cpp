// Sai: cho rằng kết quả luôn không âm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    long long khong = -1, duoc = 300000000000000LL;

    while (duoc - khong > 1) {
        long long giua = (duoc + khong) / 2, tong = 0, bot = 0;

        for (long long x : a) {
            tong = max(0LL, tong + x);

            if (tong > giua) {
                bot += tong - giua;
                tong = giua;
            }
        }

        (bot <= k ? duoc : khong) = giua;
    }

    cout << duoc << endl;

    return 0;
}
