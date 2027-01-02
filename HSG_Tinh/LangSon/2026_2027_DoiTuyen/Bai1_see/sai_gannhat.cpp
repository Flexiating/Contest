// Sai: mỗi phía chỉ đếm người cùng chiều cao gần nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    cin >> q;
    while (q--) {
        int n;
        cin >> n;
        vector<int> h(n), kq(n), st;
        for (int i = 0; i < n; i++) {
            cin >> h[i];
            while (!st.empty() && h[st.back()] < h[i]) st.pop_back();
            if (!st.empty() && h[st.back()] == h[i]) kq[st.back()]++, kq[i]++, st.pop_back();
            st.push_back(i);
        }
        for (int x : kq) cout << x << ' ';
        cout << '\n';
    }
    return 0;
}
