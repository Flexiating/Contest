// SAI: đọc a_i vào biến 64 bit, hỏng khi a_i lớn hơn khoảng 1.8 * 10^19.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    long long x;
    cin >> n >> x >> m;

    vector<int> dem(m, 0);
    dem[0] = 1;
    long long s = 0, kq = 0;

    while (n--) {
        unsigned long long a = 0;
        string so;
        cin >> so;
        for (char c : so) a = a * 10 + (c - '0');    // tràn số

        long long p = 1 % m, c = a % m;
        for (long long e = x; e; e /= 2) {
            if (e & 1) p = p * c % m;
            c = c * c % m;
        }

        s = (s + p) % m;
        kq += dem[s]++;
    }

    cout << kq << endl;

    return 0;
}
