// Lời giải trâu: cộng lần lượt từng số, O(N).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    volatile long long tong = 0;    // volatile để trình dịch không tự đổi thành công thức
    for (int i = 1; i < n; i++) tong = tong + i;

    cout << tong << endl;

    return 0;
}
