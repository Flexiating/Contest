// SAI: kết quả có thể tới khoảng 5 * 10^9 nhưng lưu trong biến int.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    long long x;
    cin >> n >> x >> m;

    vector<int> dem(m, 0);
    dem[0] = 1;
    long long s = 0;
    unsigned kq = 0;

    while (n--) {
        string so;
        cin >> so;

        long long c = 0, p = 1 % m;
        for (char d : so) c = (c * 10 + d - '0') % m;
        for (long long e = x; e; e /= 2) {
            if (e & 1) p = p * c % m;
            c = c * c % m;
        }

        s = (s + p) % m;
        kq += dem[s]++;
    }

    cout << (int)kq << endl;

    return 0;
}
