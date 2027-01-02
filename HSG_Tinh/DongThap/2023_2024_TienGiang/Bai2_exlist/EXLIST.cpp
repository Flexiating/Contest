// Dãy con đặc biệt - O(n)
//
// Với mỗi giá trị v, đoạn dài nhất có hai đầu bằng v đi từ lần xuất hiện đầu tiên
// tới lần xuất hiện cuối cùng của v. Vậy chỉ cần xét mỗi giá trị một đoạn, rồi
// lấy đoạn dài nhất; nếu bằng nhau thì lấy tổng lớn nhất.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> tong(n + 1, 0);
    vector<int> dau(MAX + 1, 0), cuoi(MAX + 1, 0);

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;

        tong[i] = tong[i - 1] + x;
        if (dau[x] == 0) dau[x] = i;
        cuoi[x] = i;
    }

    pair<long long, long long> totNhat = {0, 0};    // (độ dài, tổng)

    for (int v = 1; v <= MAX; v++) {
        if (dau[v] == 0) continue;

        long long doDai = cuoi[v] - dau[v] + 1;
        totNhat = max(totNhat, {doDai, tong[cuoi[v]] - tong[dau[v] - 1]});
    }

    cout << totNhat.first << ' ' << totNhat.second << endl;

    return 0;
}
