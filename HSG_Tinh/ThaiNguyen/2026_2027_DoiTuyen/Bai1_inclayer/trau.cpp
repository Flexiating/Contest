// Trâu: quét đúng như đề, O(N * số lớp).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n), cho;
    for (int &x : a) cin >> x;
    while (!a.empty()) {
        int cuoi = 0;
        cho.clear();
        for (int x : a) {
            if (x > cuoi) cout << x << ' ', cuoi = x;
            else cho.push_back(x);
        }
        cout << '\n';
        a = cho;
    }
    return 0;
}
