// Xoá đoạn ngoặc - lời giải trâu O(N^3): thử mọi cặp (L, R).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;

    long long dem = 0;

    for (int l = 0; l < n; l++) {
        for (int r = l; r < n; r++) {
            string t = s.substr(0, l) + s.substr(r + 1);

            int mo = 0;
            bool dung = true;

            for (char c : t) {
                mo += (c == '(' ? 1 : -1);

                if (mo < 0) {
                    dung = false;
                    break;
                }
            }

            dem += (dung && mo == 0);
        }
    }

    cout << dem << '\n';

    return 0;
}
