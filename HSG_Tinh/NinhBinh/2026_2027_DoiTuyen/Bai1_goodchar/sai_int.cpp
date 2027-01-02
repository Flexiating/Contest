// Sai: lưu kết quả bằng kiểu int nên bị tràn số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        string a;
        cin >> n >> k >> a;
        unsigned kq = 0;
        for (char c = 'a'; c <= 'z'; c++) {
            vector<int> d(2 * n + 1);
            int s = n, z = 0;
            d[s]++;
            for (char x : a) {
                s += x == c ? 1 : -1;
                z = x == c ? 0 : z + 1;
                if (s - k >= 0 && s - k <= 2 * n) kq += d[s - k];
                if (k < 0 && z >= -k) kq--;
                d[s]++;
            }
        }
        cout << (int)kq << '\n';
    }
    return 0;
}
