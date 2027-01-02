// Chuỗi đa dạng - O(26 * |S|)
//
// Nếu một đoạn làm được thì mọi đoạn chứa nó cũng làm được, nên dùng hai
// con trỏ: với mỗi đầu phải, đẩy đầu trái đi xa nhất có thể.
//
// Kiểm tra một đoạn khi biết số lần xuất hiện của từng chữ cái:
//   - Có ít nhất K chữ cái xuất hiện >= X lần: không cần thay.
//   - Có đúng K - 1 chữ cái như vậy: cần một chữ cái đang có X - 1 lần
//     (chữ nhận) và một kí tự thừa để thay. Kí tự thừa thuộc về chữ có
//     nhiều hơn X lần, hoặc chữ có ít hơn X lần và khác chữ nhận.
//   - Ít hơn nữa thì một lần thay không đủ.

#include <bits/stdc++.h>
using namespace std;

int K, X;
int soLan[26];

bool lamDuoc() {
    int soChuDu   = 0;  // số chữ cái xuất hiện >= X lần
    int soChuNhan = 0;  // số chữ cái xuất hiện đúng X - 1 lần
    int soChuThua = 0;  // số chữ cái có thể cho đi một kí tự

    for (int c = 0; c < 26; c++) {
        if (soLan[c] >= X) soChuDu++;
        if (soLan[c] == X - 1) soChuNhan++;
        if (soLan[c] > X || (soLan[c] > 0 && soLan[c] < X)) soChuThua++;
    }

    if (soChuDu >= K) return true;
    if (soChuDu < K - 1 || soChuNhan == 0) return false;

    // Khi X = 1, chữ nhận có 0 lần nên không bị tính là chữ thừa.
    // Khi X > 1, chữ nhận cũng nằm trong soChuThua, phải bỏ nó ra.
    int canBo = (X > 1 ? 1 : 0);

    return soChuThua - canBo >= 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> K >> X >> s;

    int n = s.size();
    int tot = n + 1;
    int trai = 0;

    for (int phai = 0; phai < n; phai++) {
        soLan[s[phai] - 'a']++;

        while (lamDuoc()) {
            tot = min(tot, phai - trai + 1);
            soLan[s[trai] - 'a']--;
            trai++;
        }
    }

    cout << (tot > n ? -1 : tot) << '\n';

    return 0;
}
