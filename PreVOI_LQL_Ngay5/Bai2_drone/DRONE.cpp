// Hệ thống điều hướng Drone. O(N*M).
// Chuỗi có x lệnh dọc và y lệnh ngang: qua mọi hoán vị, drone đi qua đúng một hình chữ nhật (x+1) x (y+1).
// Vậy chuỗi an toàn khi và chỉ khi bảng có hình chữ nhật toàn 0 cỡ (x+1) x (y+1).
// Số chuỗi có x lệnh dọc và y lệnh ngang: C(x+y, x) * 2^(x+y) (mỗi lệnh dọc là lên/xuống, mỗi lệnh ngang là trái/phải).
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

long long power(long long b, long long e) {
    long long r = 1;
    for (b %= MOD; e; e >>= 1, b = b * b % MOD)
        if (e & 1) r = r * b % MOD;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> h(m + 1, 0), wide(n + 2, 0);  // wide[c]: bề ngang lớn nhất của hình toàn 0 có chiều cao >= c
    vector<int> st;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < m; j++) h[j] = s[j] == '0' ? h[j] + 1 : 0;
        h[m] = -1;  // chốt để đẩy hết ngăn xếp
        st.clear();
        for (int j = 0; j <= m; j++) {
            while (!st.empty() && h[st.back()] >= h[j]) {
                int c = h[st.back()];
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                wide[c] = max(wide[c], j - left - 1);
            }
            st.push_back(j);
        }
    }
    for (int c = n - 1; c >= 1; c--) wide[c] = max(wide[c], wide[c + 1]);

    int L = n + m;
    vector<long long> f(L + 1, 1), g(L + 1, 1), p2(L + 1, 1);
    for (int i = 1; i <= L; i++) f[i] = f[i - 1] * i % MOD, p2[i] = p2[i - 1] * 2 % MOD;
    g[L] = power(f[L], MOD - 2);
    for (int i = L; i >= 1; i--) g[i - 1] = g[i] * i % MOD;

    long long ans = 0;
    for (int x = 0; x < n; x++)
        for (int y = 0; y < wide[x + 1]; y++)
            if (x + y > 0) ans = (ans + f[x + y] * g[x] % MOD * g[y] % MOD * p2[x + y]) % MOD;
    cout << ans << '\n';
}
