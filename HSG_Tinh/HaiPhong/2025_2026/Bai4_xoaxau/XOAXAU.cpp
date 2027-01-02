// Xoá xâu - lưu vị trí của từng chữ cái, O(n + 26 q)
//
// Với mỗi chữ cái, lưu các vị trí của nó từ trái sang phải. Mỗi thao tác tìm chữ cái nhỏ
// nhất (hoặc lớn nhất) còn vị trí chưa xoá, rồi xoá vị trí đầu tiên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string s;
    cin >> n >> q >> s;

    vector<queue<int>> viTri(26);
    for (int i = 0; i < n; i++) viTri[s[i] - 'A'].push(i);

    vector<bool> daXoa(n, false);

    while (q--) {
        int loai;
        cin >> loai;

        int chu;

        if (loai == 0) {
            chu = 0;
            while (viTri[chu].empty()) chu++;
        } else {
            chu = 25;
            while (viTri[chu].empty()) chu--;
        }

        daXoa[viTri[chu].front()] = true;
        viTri[chu].pop();
    }

    for (int i = 0; i < n; i++)
        if (!daXoa[i]) cout << s[i];

    cout << endl;

    return 0;
}
