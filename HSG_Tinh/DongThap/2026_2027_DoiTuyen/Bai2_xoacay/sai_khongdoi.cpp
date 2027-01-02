// SAI: không đổi màu đỉnh nào, hoặc đổi hết về một màu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, t = 1;
    string s;
    cin >> n >> s;
    for (int i = 1, a, b; i < n; i++) cin >> a >> b, t += s[a - 1] != s[b - 1];
    int k = count(s.begin(), s.end(), '0');
    cout << min(t, min(k, n - k) + 1) << '\n';
}
