// Dãy con - quy hoạch động, O(N^2)
//
// tang[i]: tổng lớn nhất của dãy con tăng kết thúc ở i, có ít nhất hai phần tử.
// giam[i]: tổng lớn nhất của dãy con giảm bắt đầu ở i, có ít nhất hai phần tử.
// Nếu không có dãy như vậy thì giá trị là 0. Khi i là đỉnh và cả hai khác 0 thì
// tổng của dãy là tang[i] + giam[i] - a[i].

#include <bits/stdc++.h>
using namespace std;

// Với mỗi i, tổng lớn nhất của dãy con tăng có từ hai phần tử trở lên kết thúc ở i.
vector<long long> tinhTang(const vector<long long> &a) {
    int n = a.size();
    vector<long long> f(n, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            // Trước i là riêng a[j], hoặc cả dãy tăng kết thúc ở j.
            if (a[j] < a[i]) f[i] = max(f[i], max(a[j], f[j]) + a[i]);
        }
    }

    return f;
}

int main() {
    int n;
    cin >> n;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    vector<long long> tang = tinhTang(a);

    // Dãy giảm bắt đầu ở i là dãy tăng kết thúc ở i khi đọc ngược.
    reverse(a.begin(), a.end());
    vector<long long> giam = tinhTang(a);
    reverse(a.begin(), a.end());
    reverse(giam.begin(), giam.end());

    long long totNhat = 0;

    for (int i = 0; i < n; i++) {
        if (tang[i] > 0 && giam[i] > 0) totNhat = max(totNhat, tang[i] + giam[i] - a[i]);
    }

    cout << totNhat << endl;

    return 0;
}
