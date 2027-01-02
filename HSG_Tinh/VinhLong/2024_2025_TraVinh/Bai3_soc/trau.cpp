// Lời giải trâu: thử mọi cách nhảy bằng đệ quy.

#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<long long> a;

long long nhay(int viTri) {
    long long tot = 0;    // dừng hẳn ở đây

    for (int i = viTri + 1; i <= min(n, viTri + k); i++) tot = max(tot, a[i] + nhay(i));
    return tot;
}

int main() {
    cin >> n >> k;

    a.resize(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    if (n > 22) return 1;

    cout << nhay(0) << endl;

    return 0;
}
