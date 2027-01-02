// Sai: đi lần lượt, điểm nào làm nửa đường tròn bị cắt thì dời đi; luôn giữ phía rộng hơn cho các điểm sau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, kq = 0;
    cin >> n;
    vector<int> x(n);
    for (int &v : x) cin >> v;
    int l = 0, r = *max_element(x.begin(), x.end()) + 1;
    for (int v : x) {
        if (v <= l || v >= r) kq++;
        else if (v - l > r - v) r = v;
        else l = v;
    }
    cout << kq << '\n';
    return 0;
}
