// SAI: chỉ so số ngoặc mở với số ngoặc đóng, không kiểm tra thứ tự.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;

    int tong = 0;
    for (char c : s) tong += (c == '(' ? 1 : -1);

    map<int, long long> dem;
    long long dapAn = 0;
    int p = 0;

    for (char c : s) {
        dem[p]++;
        p += (c == '(' ? 1 : -1);
        dapAn += dem[p - tong];
    }

    cout << dapAn << '\n';
}
