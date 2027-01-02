// Sai: chỉ in một số xuất hiện nhiều nhất, không kéo dài đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 1);
    map<int, int> dem;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        dem[a[i]]++;
    }

    int tot = n;
    for (int i = n; i >= 1; i--) if (dem[a[i]] > dem[a[tot]]) tot = i;

    cout << tot << ' ' << tot << endl;

    return 0;
}
