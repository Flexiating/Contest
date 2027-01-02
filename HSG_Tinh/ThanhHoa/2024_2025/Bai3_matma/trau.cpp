// Trâu: đếm lại chữ cái của từng đoạn, O(mn)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    string t, s;
    cin >> n >> m >> t >> s;

    sort(t.begin(), t.end());

    int dapAn = 0;

    for (int i = 0; i + n <= m; i++) {
        string doan = s.substr(i, n);
        sort(doan.begin(), doan.end());

        // Bỏ các dấu *, phần còn lại phải là một phần của T
        doan.erase(remove(doan.begin(), doan.end(), '*'), doan.end());

        if (includes(t.begin(), t.end(), doan.begin(), doan.end())) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
