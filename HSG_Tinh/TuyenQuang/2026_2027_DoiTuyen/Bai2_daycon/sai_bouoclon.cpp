// Sai: khi phân tích thì bỏ quên ước nguyên tố lớn còn lại sau cùng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    unordered_map<int, long long> t;
    long long kq = 0;
    while (n--) {
        int a;
        cin >> a;
        vector<int> u;
        int x = a;
        for (int p = 2; p * p <= x; p++) if (x % p == 0) {
            u.push_back(p);
            while (x % p == 0) x /= p;
        }
        long long f = 0;
        for (int p : u) f = max(f, t[p]);
        f += a;
        for (int p : u) t[p] = f;
        kq = max(kq, f);
    }
    cout << kq << '\n';
    return 0;
}
