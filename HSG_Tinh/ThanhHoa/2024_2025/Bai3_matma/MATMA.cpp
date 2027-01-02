// Mật mã - cửa sổ trượt, O(m)
//
// Một đoạn dài n của S có thể là hoán vị của T khi và chỉ khi mỗi chữ cái xuất hiện trong đoạn
// không nhiều hơn trong T: các chữ còn thiếu sẽ do các dấu * thay vào, và số lượng vừa khớp vì
// hai xâu dài bằng nhau.
//
// Khi trượt cửa sổ, duy trì số chữ cái đang bị thừa.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    string t, s;
    cin >> n >> m >> t >> s;

    vector<int> conLai(256, 0);    // số lần còn được dùng của mỗi chữ cái
    for (unsigned char c : t) conLai[c]++;

    int soChuThua = 0;
    int dapAn = 0;

    for (int i = 0; i < m; i++) {
        unsigned char vao = s[i];

        if (vao != '*') {
            conLai[vao]--;
            if (conLai[vao] == -1) soChuThua++;
        }

        if (i >= n) {
            unsigned char ra = s[i - n];

            if (ra != '*') {
                conLai[ra]++;
                if (conLai[ra] == 0) soChuThua--;
            }
        }

        if (i >= n - 1 && soChuThua == 0) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
