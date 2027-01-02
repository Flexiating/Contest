// Sai: với chữ cái lớn nhất thì xoá vị trí bên phải nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string s;
    cin >> n >> q >> s;

    vector<deque<int>> viTri(26);
    for (int i = 0; i < n; i++) viTri[s[i] - 'A'].push_back(i);

    vector<bool> daXoa(n, false);

    while (q--) {
        int loai;
        cin >> loai;

        int chu = loai == 0 ? 0 : 25;
        while (viTri[chu].empty()) chu += loai == 0 ? 1 : -1;

        if (loai == 0) {
            daXoa[viTri[chu].front()] = true;
            viTri[chu].pop_front();
        } else {
            daXoa[viTri[chu].back()] = true;
            viTri[chu].pop_back();
        }
    }

    for (int i = 0; i < n; i++)
        if (!daXoa[i]) cout << s[i];

    cout << endl;

    return 0;
}
