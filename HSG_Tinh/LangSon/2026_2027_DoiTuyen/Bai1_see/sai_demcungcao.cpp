// Sai: đếm mọi học sinh cùng chiều cao, không để ý người đứng chắn ở giữa.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    cin >> q;
    while (q--) {
        int n;
        cin >> n;
        vector<int> h(n);
        unordered_map<int, int> c;
        for (int &x : h) cin >> x, c[x]++;
        for (int x : h) cout << c[x] - 1 << ' ';
        cout << '\n';
    }
    return 0;
}
