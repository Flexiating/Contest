// Trâu: thử mọi đoạn, đếm số nhãn xuất hiện một lần, O(N^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> b(n);
    for (int &x : b) cin >> x;

    long long dapAn = 0;

    for (int i = 0; i < n; i++) {
        vector<int> dem(n + 1, 0);
        int motLan = 0;

        for (int j = i; j < n; j++) {
            dem[b[j]]++;
            if (dem[b[j]] == 1) motLan++;
            if (dem[b[j]] == 2) motLan--;

            if (j >= i + 2 && dem[b[i]] == 1 && dem[b[j]] == 1) dapAn += motLan - 2;
        }
    }

    cout << dapAn << endl;

    return 0;
}
