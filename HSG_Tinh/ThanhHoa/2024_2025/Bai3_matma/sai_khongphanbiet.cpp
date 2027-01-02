// Sai: coi chữ hoa và chữ thường là một.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    string t, s;
    cin >> n >> m >> t >> s;

    vector<int> conLai(256, 0);
    for (char c : t) conLai[tolower(c)]++;

    int thua = 0, dapAn = 0;

    for (int i = 0; i < m; i++) {
        int vao = tolower(s[i]);
        if (vao != '*' && --conLai[vao] == -1) thua++;

        if (i >= n) {
            int ra = tolower(s[i - n]);
            if (ra != '*' && ++conLai[ra] == 0) thua--;
        }

        if (i >= n - 1 && thua == 0) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
