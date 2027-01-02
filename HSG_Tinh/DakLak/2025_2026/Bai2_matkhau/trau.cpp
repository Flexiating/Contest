// Trâu: với mỗi kí tự, so sánh với mọi kí tự khác của xâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    while (n--) {
        string s;
        cin >> s;

        for (size_t i = 0; i < s.size(); i++) {
            int soLan = 0;
            for (size_t j = 0; j < s.size(); j++) soLan += s[i] == s[j];

            if (soLan == 1) cout << s[i];
        }
    }

    cout << endl;

    return 0;
}
