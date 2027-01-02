// SAI: vẫn nhận nhóm bắt đầu bằng chữ số 0, ví dụ 011 thành 11.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    s += ' ';

    vector<char> hop(5'000'001, 0);
    hop[0] = hop[1] = 1;
    for (int p = 2; p * p <= 5'000'000; p++) {
        if (!hop[p]) for (int j = p * p; j <= 5'000'000; j += p) hop[j] = 1;
    }

    int dem = 0, x = 0, kq = 0;
    for (char c : s) {
        if (isdigit(c)) {
            dem++;
            x = min(5'000'000LL, x * 10LL + c - '0');
        } else {
            if (!hop[x]) kq = max(kq, x);
            x = 0;
        }
    }

    cout << dem << '\n' << kq << endl;

    return 0;
}
