// Chia sẻ tài liệu - hoán vị không có điểm cố định, O(n)
//
// Gọi D(n) là số cách phát. Người n nhận tài liệu của người i, có n - 1 cách chọn i. Nếu người i nhận lại tài liệu của người
// n thì n - 2 người còn lại có D(n - 2) cách. Nếu không, coi tài liệu của n là tài liệu mà người i không được nhận, có
// D(n - 1) cách. Vậy D(n) = (n - 1) * (D(n - 1) + D(n - 2)).

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    int n;
    cin >> n;

    vector<long long> d(n + 2, 0);
    d[0] = 1;
    d[1] = 0;

    for (int i = 2; i <= n; i++) d[i] = (i - 1) * (d[i - 1] + d[i - 2]) % MOD;

    cout << d[n] << '\n';

    return 0;
}
