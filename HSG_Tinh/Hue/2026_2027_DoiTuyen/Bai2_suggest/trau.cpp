// Lời giải trâu: mỗi lần hỏi, duyệt mọi lệnh đã có.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    vector<pair<int, string>> lenh;    // (-độ phổ biến, lệnh): nhỏ nhất là tốt nhất

    while (q--) {
        int loai;
        string s;
        cin >> loai >> s;

        if (loai == 1) {
            int x;
            cin >> x;
            lenh.push_back({-x, s});
            continue;
        }

        const pair<int, string> *tot = nullptr;

        for (const auto &l : lenh)
            if (l.second.compare(0, s.size(), s) == 0 && (!tot || l < *tot)) tot = &l;

        cout << (tot ? tot->second : "-1") << '\n';
    }

    return 0;
}
