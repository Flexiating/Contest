// Sai: không đổi chỗ chữ cái, chỉ đếm xâu con có nửa đầu giống hệt nửa sau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int n = s.size();
    long long ketQua = 0;

    for (int d = 1; 2 * d <= n; d++) {
        int bang = 0;
        for (int i = 0; i + d < n; i++) {
            bang = s[i] == s[i + d] ? bang + 1 : 0;
            ketQua += bang >= d;
        }
    }

    cout << ketQua << '\n';
    return 0;
}
