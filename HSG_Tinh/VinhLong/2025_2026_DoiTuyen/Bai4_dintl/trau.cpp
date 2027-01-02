// Lời giải trâu: giao từng tài liệu cho máy sẽ in xong nó sớm nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long t;
    int n;
    cin >> t >> n;

    // (thời điểm in xong nếu nhận thêm một tài liệu, thời gian in)
    priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<>> may;

    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        may.push({a, a});
    }

    long long xong = 0;

    while (t--) {
        auto [thoiDiem, a] = may.top();
        may.pop();

        xong = thoiDiem;
        may.push({thoiDiem + a, a});
    }

    cout << xong << endl;

    return 0;
}
