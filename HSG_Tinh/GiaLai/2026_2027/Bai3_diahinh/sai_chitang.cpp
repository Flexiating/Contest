// Sai: chỉ xét dãy tăng hoặc dãy giảm, quên dãy tăng rồi giảm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n), w(n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        for (int x = a[i]; x; x /= 10) w[i] += x % 10;
    }

    int kq = 0;
    for (int luot = 0; luot < 2; luot++) {
        map<int, int> f;
        for (int i = 0; i < n; i++) {
            auto it = f.lower_bound(a[i]);
            int tot = w[i] + (it == f.begin() ? 0 : prev(it)->second);
            if (it != f.end() && it->first == a[i] && it->second >= tot) continue;
            while (it != f.end() && it->second <= tot) it = f.erase(it);
            f[a[i]] = tot, kq = max(kq, tot);
        }
        reverse(a.begin(), a.end()), reverse(w.begin(), w.end());
    }
    printf("%d\n", kq);
    return 0;
}
