// Sai: các tên giống nhau ở nhiều chỗ chỉ được tính một lần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    size_t lon = 1;
    set<string> ten;

    while (n--) {
        string s, t;
        cin >> s;
        s += 'W';

        for (char c : s) {
            if (c != 'W' && c != 'A' && c != 'R') {
                t += c;
                continue;
            }

            if (t.size() > lon) lon = t.size(), ten.clear();
            if (t.size() == lon) ten.insert(t);
            t.clear();
        }
    }

    if (ten.empty()) cout << "NO" << endl;
    else cout << lon << ' ' << ten.size() << endl;

    return 0;
}
