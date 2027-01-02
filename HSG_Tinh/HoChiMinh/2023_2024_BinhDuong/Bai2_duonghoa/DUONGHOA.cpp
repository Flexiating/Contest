// Đường hoa - hai con trỏ, O(n)
//
// Với mỗi chậu cuối, giữ đoạn ngắn nhất kết thúc ở đó mà vẫn đủ m màu. Khi chậu cuối
// đi sang phải thì chậu đầu không bao giờ phải lùi lại.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1'000'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    vector<int> dem(MAX + 1, 0);    // số chậu của mỗi màu trong đoạn đang xét
    int soMau = 0, dau = 0, nganNhat = n;

    for (int cuoi = 0; cuoi < n; cuoi++) {
        if (dem[a[cuoi]]++ == 0) soMau++;

        // Bỏ chậu đầu khi màu của nó còn xuất hiện ở phía sau.
        while (dem[a[dau]] > 1) dem[a[dau++]]--;

        if (soMau == m) nganNhat = min(nganNhat, cuoi - dau + 1);
    }

    cout << nganNhat << endl;

    return 0;
}
