// SAI: chỉ kiểm tra số lượng, không kiểm tra thứ tự.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, mo = 0, dong = 0;
        string s;
        cin >> n >> s;
        for (int i = 0, a, b; i < n; i++) cin >> a >> b, mo += s[a - 1] == '(' && s[b - 1] == '(', dong += s[a - 1] == ')' && s[b - 1] == ')';
        cout << (n % 2 == 0 && mo <= n / 2 && dong <= n / 2 ? "Yes\n" : "No\n");
    }
}
