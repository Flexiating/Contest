// Mật khẩu - đếm số lần xuất hiện của từng chữ cái, O(tổng độ dài)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    string matKhau;

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;

        int dem[26] = {0};
        for (char c : s) dem[c - 'A']++;

        for (int c = 0; c < 26; c++) {
            if (dem[c] == 1) matKhau += char('A' + c);
        }
    }

    cout << matKhau << endl;

    return 0;
}
