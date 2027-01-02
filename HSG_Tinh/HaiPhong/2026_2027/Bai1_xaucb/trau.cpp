// Lời giải trâu: thử mọi đoạn con và đếm lại từ đầu, O(|S|^3).

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int n = s.size(), dapAn = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            int chu = 0, so = 0;

            for (int k = i; k <= j; k++) {
                if (isalpha(s[k]))
                    chu++;
                else
                    so++;
            }

            if (chu == so) dapAn = max(dapAn, j - i + 1);
        }
    }

    cout << dapAn << endl;

    return 0;
}
