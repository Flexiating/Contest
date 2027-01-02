// Lời giải trâu: đổi chỗ rồi tính lại thứ tự từ đầu, O(k^2) mỗi câu hỏi.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    int k, n;
    cin >> k >> n;

    vector<int> p(k);
    for (int &x : p) cin >> x;

    while (n--) {
        int a, b;
        cin >> a >> b;
        swap(p[a - 1], p[b - 1]);

        long long thuTu = 0;

        for (int i = 0; i < k; i++) {
            int dem = 0;
            for (int j = i + 1; j < k; j++) dem += p[j] < p[i];
            thuTu = (thuTu * (k - i) + dem) % MOD;
        }

        cout << (thuTu + 1) % MOD << '\n';
        swap(p[a - 1], p[b - 1]);
    }

    return 0;
}
