// Xoá đoạn ngoặc - O(N)
//
// Sau khi xoá [L, R] còn lại phần đầu S[1..L-1] và phần cuối S[R+1..N].
// Chuỗi còn lại đúng khi:
//   - phần đầu không có lúc nào thừa ngoặc đóng, và còn h ngoặc mở;
//   - phần cuối, đọc từ phải sang, không có lúc nào thừa ngoặc mở,
//     và còn đúng h ngoặc đóng.
//
// Cho R chạy từ trái sang, lưu lại số phần đầu hợp lệ theo từng h.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    // dong[r]: số ngoặc đóng còn dư của S[r+1..n], hoặc -1 nếu phần cuối hỏng
    vector<int> dong(n + 1, -1);
    dong[n] = 0;

    for (int r = n - 1; r >= 0; r--) {
        dong[r] = dong[r + 1] + (s[r] == ')' ? 1 : -1);

        if (dong[r] < 0) break;
    }

    vector<int> soPhanDau(n + 2, 0);
    long long dapAn = 0;

    int mo = 0;              // số ngoặc mở còn dư của phần đầu
    bool phanDauTot = true;

    for (int r = 1; r <= n; r++) {
        // Thêm phần đầu S[1..r-1], ứng với L = r.
        if (phanDauTot) soPhanDau[mo]++;

        if (dong[r] >= 0) dapAn += soPhanDau[dong[r]];

        mo += (s[r - 1] == '(' ? 1 : -1);

        if (mo < 0) {
            phanDauTot = false;
            mo = 0;
        }
    }

    cout << dapAn << '\n';

    return 0;
}
