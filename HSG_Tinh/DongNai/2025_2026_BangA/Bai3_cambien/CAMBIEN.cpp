// Cảm biến - O(100 * N)
//
// Các giá trị không quá 100 nên chỉ quan tâm các tổng không quá 100.
// Duyệt dãy từ trái sang phải, giữ:
//   mot[t]: số phần tử đã qua có giá trị t
//   hai[t]: số cặp đã qua có tổng t
//   ba[t] : số bộ ba đã qua có tổng t
// Khi phần tử x đóng vai a_p, có ba[x] bộ thoả mãn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAX = 100;

    int n;
    cin >> n;

    vector<long long> mot(MAX + 1, 0), hai(MAX + 1, 0), ba(MAX + 1, 0);
    long long dapAn = 0;

    while (n--) {
        int x;
        cin >> x;

        dapAn += ba[x];

        // Cập nhật ba trước, rồi hai, rồi mot để x không được dùng hai lần.
        for (int t = 0; t + x <= MAX; t++) ba[t + x] += hai[t];
        for (int t = 0; t + x <= MAX; t++) hai[t + x] += mot[t];

        mot[x]++;
    }

    cout << dapAn << '\n';

    return 0;
}
