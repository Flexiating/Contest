// Xâu ngoặc đúng - O(N log N)
//
// Từ mỗi cặp giữ lại một kí tự. Hai kí tự cùng là '(' thì giữ kí tự đứng trước,
// cùng là ')' thì giữ kí tự đứng sau: cách kia không bao giờ tốt hơn.
//
// Cặp gồm một '(' ở p và một ')' ở q: lúc đầu coi như giữ ')'. Nếu đổi sang giữ
// '(' thì số dư (số '(' trừ số ')') tăng 1 kể từ vị trí p và tăng thêm 1 kể từ
// vị trí q. Cần đổi đúng (N / 2 - số cặp "((") cặp.
//
// Duyệt từ trái sang. Khi số dư âm thì phải đổi một cặp đã có ít nhất một kí tự
// đi qua; trong các cặp đó, cặp có kí tự sau gần nhất là tốt nhất. Đổi thêm chỉ
// làm số dư tăng, nên chỉ cần số cặp buộc phải đổi không vượt quá số cho phép.

#include <bits/stdc++.h>
using namespace std;

bool lamDuoc(int n, const string &s, const vector<pair<int, int>> &cap) {
    int doDai = 2 * n;
    vector<int> thayDoi(doDai, 0);     // thay đổi của số dư tại mỗi vị trí
    vector<int> capMo(doDai, -1);      // kí tự sau của cặp lẫn lộn bắt đầu ở đây
    int canDoi = n / 2;

    for (auto [a, b] : cap) {
        if (s[a] == s[b]) {
            if (s[a] == '(') {
                thayDoi[a]++;
                canDoi--;
            } else {
                thayDoi[b]--;
            }
        } else {
            int q = (s[a] == ')' ? a : b);

            thayDoi[q]--;
            capMo[a] = b;
        }
    }

    if (n % 2 == 1 || canDoi < 0) return false;

    priority_queue<int, vector<int>, greater<int>> sanSang;   // theo kí tự sau
    int soDu = 0;

    for (int i = 0; i < doDai; i++) {
        soDu += thayDoi[i];
        if (capMo[i] != -1) sanSang.push(capMo[i]);

        while (soDu < 0) {
            if (sanSang.empty() || canDoi == 0) return false;

            int sau = sanSang.top();
            sanSang.pop();
            canDoi--;

            soDu++;                        // phần tăng ở kí tự trước
            if (sau <= i) soDu++;          // phần tăng ở kí tự sau
            else          thayDoi[sau]++;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        vector<pair<int, int>> cap(n);

        for (auto &[a, b] : cap) {
            cin >> a >> b;
            a--;
            b--;
        }

        cout << (lamDuoc(n, s, cap) ? "Yes" : "No") << '\n';
    }

    return 0;
}
