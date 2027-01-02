// Chuỗi đa dạng - lời giải trâu: thử mọi đoạn và mọi cách thay một kí tự.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int k, x;
    string s;
    cin >> k >> x >> s;

    auto daDang = [&](const string &t) {
        int soChu = 0;

        for (char c = 'a'; c <= 'z'; c++) {
            soChu += count(t.begin(), t.end(), c) >= x;
        }

        return soChu >= k;
    };

    int n = s.size();

    for (int dai = 1; dai <= n; dai++) {
        for (int i = 0; i + dai <= n; i++) {
            string t = s.substr(i, dai);

            for (int j = 0; j < dai; j++) {
                char cu = t[j];

                for (char c = 'a'; c <= 'z'; c++) {
                    t[j] = c;

                    if (daDang(t)) {
                        cout << dai << '\n';
                        return 0;
                    }
                }

                t[j] = cu;
            }
        }
    }

    cout << -1 << '\n';

    return 0;
}
