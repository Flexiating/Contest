// Lát sàn - lời giải trâu: đặt từng viên gạch, hết chỗ thì dừng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int soSan, dai, rong, canhGach;
    cin >> soSan >> dai >> rong >> canhGach;

    long long dem = 0;

    for (int x = 0; x + canhGach <= dai * 100; x += canhGach) {
        for (int y = 0; y + canhGach <= rong * 100; y += canhGach) {
            dem++;
        }
    }

    cout << dem * soSan << '\n';

    return 0;
}
