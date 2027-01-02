// Xoá cây hai màu - O(N)
//
// Chọn trước màu cuối cùng của mỗi đỉnh (màu lúc đỉnh bị xoá). Đổi màu xong rồi mới
// xoá thì không tốn thêm, nên số thao tác là
//     (số đỉnh bị đổi màu) + (số thành phần liên thông cùng màu).
// Trên cây, số thành phần bằng 1 + số cạnh có hai đầu khác màu.
//
// f[u][c]: chi phí ít nhất trong cây con của u khi màu cuối của u là c, chưa tính
// thành phần đầu tiên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;

        ke[a].push_back(b);
        ke[b].push_back(a);
    }

    // Thứ tự duyệt từ gốc, để tính f theo chiều ngược lại mà không cần đệ quy.
    vector<int> cha(n + 1, 0), thuTu = {1};

    for (int i = 0; i < (int) thuTu.size(); i++) {
        int u = thuTu[i];

        for (int v : ke[u]) {
            if (v == cha[u]) continue;

            cha[v] = u;
            thuTu.push_back(v);
        }
    }

    vector<array<int, 2>> f(n + 1, {0, 0});

    for (int i = n - 1; i >= 0; i--) {
        int u = thuTu[i], p = cha[u];

        f[u][s[u - 1] == '0' ? 1 : 0]++;   // phải đổi màu u

        for (int c : {0, 1}) f[p][c] += min(f[u][c], f[u][1 - c] + 1);
    }

    cout << min(f[1][0], f[1][1]) + 1 << '\n';

    return 0;
}
