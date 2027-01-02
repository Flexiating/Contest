// Sai: bỏ qua điều kiện thứ ba, chỉ chia thành ít nhất các dãy con tăng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    multiset<int> cuoi;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        auto it = cuoi.lower_bound(x);
        if (it != cuoi.begin()) cuoi.erase(prev(it));

        cuoi.insert(x);
    }

    cout << cuoi.size() << endl;

    return 0;
}
