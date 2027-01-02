// Sai: mỗi giây virus chỉ ảnh hưởng tới hai virus đứng cạnh.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        string s;
        cin >> s;
        int n = s.size(), kq = 0;
        char m = *max_element(s.begin(), s.end());
        vector<int> d(n, n);
        for (int i = 0; i < n; i++) d[i] = s[i] == m ? 0 : i ? d[i - 1] + 1 : n;
        for (int i = n - 2; i >= 0; i--) d[i] = min(d[i], d[i + 1] + 1);
        for (int x : d) kq = max(kq, x);
        cout << kq << '\n';
    }
    return 0;
}
