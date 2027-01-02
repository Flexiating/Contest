// Số nguyên tố lớn nhất - sàng và duyệt xâu, O(|S| + MAX log log MAX)
//
// Mỗi nhóm chữ số liên tiếp dài nhất có thể là một số. Nhóm bắt đầu bằng chữ số 0
// thì bỏ. Mọi số hợp lệ không quá 5 * 10^6 nên sàng trước các số nguyên tố.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 5'000'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<char> hopSo(MAX + 1, 0);
    hopSo[0] = hopSo[1] = 1;

    for (int p = 2; p * p <= MAX; p++) {
        if (hopSo[p]) continue;
        for (int boi = p * p; boi <= MAX; boi += p) hopSo[boi] = 1;
    }

    string s;
    cin >> s;

    int soChuSo = 0, lonNhat = 0;
    int n = s.size();

    for (int i = 0; i < n;) {
        if (!isdigit(s[i])) {
            i++;
            continue;
        }

        // [i, j) là nhóm chữ số dài nhất bắt đầu ở i.
        int j = i, giaTri = 0;
        bool hopLe = (s[i] != '0');

        while (j < n && isdigit(s[j])) {
            if (hopLe) giaTri = giaTri * 10 + (s[j] - '0');
            j++;
        }

        soChuSo += j - i;
        if (hopLe && !hopSo[giaTri]) lonNhat = max(lonNhat, giaTri);

        i = j;
    }

    cout << soChuSo << '\n' << lonNhat << endl;

    return 0;
}
