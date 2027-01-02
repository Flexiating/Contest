// Dãy con dài nhất - duyệt một lần, O(N)
//
// Giữ độ dài và tổng của đoạn tăng nghiêm ngặt đang kết thúc ở phần tử hiện tại. Sau mỗi phần tử, so cặp (độ dài, tổng) với
// cặp tốt nhất đã có.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    pair<int, long long> totNhat = {0, 0};
    int doDai = 0, truoc = 0;
    long long tong = 0;

    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;

        if (i > 0 && a > truoc) {
            doDai++;
            tong += a;
        } else {
            doDai = 1;
            tong = a;
        }

        truoc = a;
        totNhat = max(totNhat, {doDai, tong});
    }

    cout << totNhat.second << '\n';

    return 0;
}
