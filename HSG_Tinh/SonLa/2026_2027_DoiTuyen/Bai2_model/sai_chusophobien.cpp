// Sai: luôn chọn chữ số đích là chữ số xuất hiện nhiều nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;
    char d = '0';
    for (char c = '0'; c <= '9'; c++) if (count(s.begin(), s.end(), c) > count(s.begin(), s.end(), d)) d = c;
    int c = 0, t = k - count(s.begin(), s.end(), d);
    string x = s;
    for (int e = 1; e < 10; e++) {
        for (int i = 0; i < n; i++) if (t > 0 && s[i] - d == e) x[i] = d, c += e, t--;
        for (int i = n - 1; i >= 0; i--) if (t > 0 && d - s[i] == e) x[i] = d, c += e, t--;
    }
    cout << c << '\n' << x << '\n';
    return 0;
}
