// Đếm đoạn con - lời giải trâu O(N^2): thử mọi đoạn con.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    long long dapAn = 0;

    for (int i = 0; i < n; i++) {
        int dem[4] = {0, 0, 0, 0};

        for (int j = i; j < n; j++) {
            dem[a[j]]++;

            set<int> khac;
            int soLoai = 0;

            for (int c : dem) {
                if (c > 0) {
                    khac.insert(c);
                    soLoai++;
                }
            }

            dapAn += (soLoai == 3 && khac.size() == 1);
        }
    }

    cout << dapAn << '\n';

    return 0;
}
