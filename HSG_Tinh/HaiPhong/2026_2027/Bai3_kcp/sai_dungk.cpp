// Sai: chỉ nhận tổng của đúng K bình phương, quên các tổng ít số hạng hơn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    long long ca = accumulate(a.begin(), a.end(), 0LL);
    unordered_set<long long> chinhPhuong;

    for (long long x = 1; x * x <= ca; x++) {
        long long s = 0;
        for (long long y = x; y < x + k; y++) s += y * y;
        chinhPhuong.insert(s);
    }

    set<long long> tong = {0};

    for (long long x : a) {
        vector<long long> moi;
        for (long long s : tong) moi.push_back(s + x);
        tong.insert(moi.begin(), moi.end());
    }

    long long dapAn = 0;

    for (long long s : tong)
        if (chinhPhuong.count(s)) dapAn = s;

    cout << dapAn << endl;

    return 0;
}
