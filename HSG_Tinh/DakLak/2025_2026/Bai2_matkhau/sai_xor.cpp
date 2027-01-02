// Sai: lấy XOR mọi kí tự, chỉ đúng khi các chữ cái khác xuất hiện một số chẵn lần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    string kq;

    while (n--) {
        string s;
        cin >> s;

        char x = 0;
        for (char c : s) x ^= c;
        kq += x >= 'A' && x <= 'Z' ? x : 'A';
    }

    cout << kq << endl;

    return 0;
}
