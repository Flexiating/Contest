// Sai: khi bằng độ phổ biến thì giữ lệnh được thêm trước.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    vector<array<int, 26>> con(1);
    vector<pair<int, int>> tot(1, {0, -1});
    vector<string> lenh;
    con[0].fill(0);

    while (q--) {
        int loai;
        string s;
        cin >> loai >> s;

        int nut = 0;

        if (loai == 1) {
            int x;
            cin >> x;
            lenh.push_back(s);

            for (char c : s) {
                if (!con[nut][c - 'a']) {
                    con[nut][c - 'a'] = con.size();
                    con.push_back({});
                    con.back().fill(0);
                    tot.push_back({0, -1});
                }

                nut = con[nut][c - 'a'];
                if (x > tot[nut].first) tot[nut] = {x, (int)lenh.size() - 1};
            }
        } else {
            bool co = true;

            for (char c : s) {
                nut = con[nut][c - 'a'];
                if (!nut) { co = false; break; }
            }

            cout << (co ? lenh[tot[nut].second] : "-1") << '\n';
        }
    }

    return 0;
}
