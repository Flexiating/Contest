// SAI: chỉ dùng hình chữ nhật toàn 0 có diện tích lớn nhất.
#include <bits/stdc++.h>
using namespace std;
int main() { int n, m; cin >> n >> m; vector<int> h(m, 0); int A = 0, H = 0, W = 0;
    for (int i = 0; i < n; i++) { string s; cin >> s; for (int j = 0; j < m; j++) h[j] = s[j] == '0' ? h[j] + 1 : 0;
        vector<int> L(m), R(m), st; for (int j = 0; j < m; j++) { while (st.size() && h[st.back()] >= h[j]) st.pop_back(); L[j] = st.size() ? st.back() : -1; st.push_back(j); }
        st.clear(); for (int j = m - 1; j >= 0; j--) { while (st.size() && h[st.back()] >= h[j]) st.pop_back(); R[j] = st.size() ? st.back() : m; st.push_back(j); if (h[j] * (R[j] - L[j] - 1) > A) A = h[j] * (R[j] - L[j] - 1), H = h[j], W = R[j] - L[j] - 1; } }
    const int P = 998244353; vector<int> way(m, 0); long long ans = 0;
    for (int x = 0; x < H; x++) for (int y = 0; y < W; y++) { if (!x && !y) way[y] = 1; else way[y] = 2LL * ((x ? way[y] : 0) + (y ? way[y - 1] : 0)) % P; if (x + y) ans += way[y]; }
    cout << ans % P << '\n'; }
