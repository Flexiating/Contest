// Số báo danh - so từng kí tự với mẫu "CC-NNN.NN".

#include <bits/stdc++.h>
using namespace std;

bool khop(char kiTu, char mau) {
    if (mau == 'C') return 'A' <= kiTu && kiTu <= 'Z';
    if (mau == 'N') return '0' <= kiTu && kiTu <= '9';

    return kiTu == mau;
}

int main() {
    const string mau = "CC-NNN.NN";

    string s;
    getline(cin, s);

    if (!s.empty() && s.back() == '\r') s.pop_back();

    int n = s.size(), m = mau.size();

    // Sai ở vị trí đầu tiên không khớp; thiếu hay thừa kí tự cũng là không khớp.
    for (int i = 0; i < max(n, m); i++) {
        if (i >= n || i >= m || !khop(s[i], mau[i])) {
            cout << i + 1 << '\n';
            return 0;
        }
    }

    cout << 0 << '\n';

    return 0;
}
