// Xâu con - đếm cặp, O(n)
//
// Một xâu con đặc biệt được xác định bởi hai đầu: một đầu là nguyên âm, đầu kia là phụ âm. Mỗi cặp gồm một
// vị trí nguyên âm và một vị trí phụ âm cho đúng một xâu con, nên đáp án là tích hai số lượng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    long long soNguyenAm = 0;

    for (char c : s) {
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') soNguyenAm++;
    }

    long long soPhuAm = (long long)s.size() - soNguyenAm;

    cout << soNguyenAm * soPhuAm << endl;

    return 0;
}
