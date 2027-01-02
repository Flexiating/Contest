// Trâu: thử mọi cặp (a, b), kiểm tra nguyên tố bằng chia thử.

#include <bits/stdc++.h>
using namespace std;

bool nguyenTo(long long x) {
    if (x < 2) return false;

    for (long long i = 2; i * i <= x; i++) {
        if (x % i == 0) return false;
    }

    return true;
}

int main() {
    long long L, R;
    cin >> L >> R;

    int dapAn = 0;

    for (long long a = L; a <= R; a++) {
        for (long long b = a + 1; b <= R; b++) {
            if (nguyenTo(b * b - a * a)) dapAn++;
        }
    }

    cout << dapAn << endl;

    return 0;
}
