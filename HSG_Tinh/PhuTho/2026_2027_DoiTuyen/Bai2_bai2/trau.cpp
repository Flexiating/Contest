// Trâu: đếm số hình phủ từng ô, chỉ dùng khi toạ độ không quá 300.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<vector<int>> c(301, vector<int>(301));
    while (n--) {
        int a, b, x, y;
        cin >> a >> b >> x >> y;
        if (max(x, y) > 300) return 0;
        for (int i = a; i < x; i++) for (int j = b; j < y; j++) c[i][j]++;
    }
    int kq = 0;
    for (auto &h : c) for (int x : h) kq += x >= k;
    cout << kq << '\n';
    return 0;
}
