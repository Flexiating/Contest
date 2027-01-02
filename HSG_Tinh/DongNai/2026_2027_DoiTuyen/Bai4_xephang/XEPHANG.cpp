// Xếp hàng - O(N^2)
//
// Với đoạn [i, j], cần ít thao tác nhất, và trong các cách đó cần dãy còn lại
// dài nhất. Gộp hai mục tiêu thành một số: gia = thao tác * HE_SO - độ dài, rồi
// tìm gia nhỏ nhất:
//   - ghép hai đầu thành một cặp: thêm 2 vào độ dài, tốn 1 thao tác nếu khác màu;
//   - xoá đầu trái hoặc xoá đầu phải: tốn 1 thao tác.
//
// Tính theo i giảm dần, chỉ giữ hai hàng của bảng.

#include <bits/stdc++.h>
using namespace std;

const int HE_SO = 10000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 2);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<int> duoi(n + 2, 0), nay(n + 2, 0);   // hàng i + 1 và hàng i

    for (int i = n; i >= 1; i--) {
        nay[i - 1] = 0;    // đoạn rỗng
        nay[i] = -1;       // một phần tử: độ dài 1, không tốn thao tác

        for (int j = i + 1; j <= n; j++) {
            int ghep = duoi[j - 1] - 2 + (a[i] != a[j] ? HE_SO : 0);
            int xoa = min(duoi[j], nay[j - 1]) + HE_SO;

            nay[j] = min(ghep, xoa);
        }

        swap(duoi, nay);
    }

    int gia = duoi[n];
    int thaoTac = (gia + HE_SO - 1) / HE_SO;

    cout << thaoTac << '\n';
    cout << thaoTac * HE_SO - gia << '\n';

    return 0;
}
