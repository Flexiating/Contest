// Sai: ở cùng khoảng cách luôn đổi từ trái sang phải.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;
    pair<int, string> kq = {INT_MAX, ""};
    for (char d = '0'; d <= '9'; d++) {
        string x = s;
        int c = 0, t = k - count(s.begin(), s.end(), d);
        for (int e = 1; e < 10; e++) for (int i = 0; i < n; i++) if (t > 0 && abs(s[i] - d) == e) x[i] = d, c += e, t--;
        kq = min(kq, {c, x});
    }
    cout << kq.first << '\n' << kq.second << '\n';
    return 0;
}
