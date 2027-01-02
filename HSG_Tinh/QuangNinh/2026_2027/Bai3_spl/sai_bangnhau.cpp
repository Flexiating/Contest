// Sai: chỉ tránh hai số bằng nhau trong một đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    set<int> co;
    int dem = 1;

    while (n--) {
        int a;
        cin >> a;
        if (co.count(a)) co.clear(), dem++;
        co.insert(a);
    }

    cout << dem << '\n';
    return 0;
}
