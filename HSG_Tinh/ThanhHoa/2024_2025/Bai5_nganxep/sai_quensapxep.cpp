// Sai: quên sắp theo thứ tự xếp vào, tìm dãy con tăng ngay trên dãy b.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n), b(n), duoi;
        for (int &x : a) cin >> x;
        for (int &x : b) cin >> x;

        for (int x : b) {
            auto it = lower_bound(duoi.begin(), duoi.end(), x);

            if (it == duoi.end()) duoi.push_back(x);
            else *it = x;
        }

        cout << duoi.size() << '\n';
    }

    return 0;
}
