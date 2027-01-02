// So sánh - mảng đếm, O(N + M)
//
// Đếm số lần xuất hiện của từng giá trị trong dãy A. Mỗi số b_j tạo ra đúng dem[b_j] cặp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> dem(1000001, 0);

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        dem[x]++;
    }

    long long dapAn = 0;

    for (int j = 0; j < m; j++) {
        int x;
        cin >> x;
        dapAn += dem[x];
    }

    cout << dapAn << endl;

    return 0;
}
