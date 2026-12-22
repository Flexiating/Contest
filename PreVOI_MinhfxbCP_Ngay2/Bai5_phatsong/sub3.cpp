// PHATSONG - Subtask 3 (đường truyền i nối trạm i và i+1). Độ phức tạp O(N).
// Ý tưởng: cặp (u, v), u < v, dùng các đường truyền u, u+1, ..., v-1. Đoạn càng dài thì giao càng hẹp,
// nên với mỗi v, các u hợp lệ là một đoạn liên tiếp [t, v-1] và t không giảm khi v tăng: hai con trỏ.
// Hai hàng đợi đơn điệu giữ max l và min r của cửa sổ.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("phatsong.inp", "r")) { freopen("phatsong.inp", "r", stdin); freopen("phatsong.out", "w", stdout); }
    int n; ll K; cin >> n >> K;
    vector<ll> l(n), r(n);
    for (int i = 1; i < n; i++) { int u, v; cin >> u >> v >> l[i] >> r[i]; }
    deque<int> mx, mn;
    ll ans = 0; int t = 1;
    for (int i = 1; i < n; i++) {                 // i: đường truyền cuối, tức v = i + 1
        while (!mx.empty() && l[mx.back()] <= l[i]) mx.pop_back();
        while (!mn.empty() && r[mn.back()] >= r[i]) mn.pop_back();
        mx.push_back(i); mn.push_back(i);
        while (t <= i && r[mn.front()] - l[mx.front()] < K) {
            t++;
            while (!mx.empty() && mx.front() < t) mx.pop_front();
            while (!mn.empty() && mn.front() < t) mn.pop_front();
        }
        ans += i - t + 1;
    }
    cout << ans << "\n";
}
