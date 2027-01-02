// Sai: dùng số nguyên 32 bit cho kết quả.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    unordered_map<int, int> dem;
    dem[0] = 1;
    int p = 0;
    unsigned ketQua = 0;

    for (char c : s) ketQua += dem[p ^= 1 << (c - 'a')]++;

    cout << (int)ketQua << '\n';
    return 0;
}
