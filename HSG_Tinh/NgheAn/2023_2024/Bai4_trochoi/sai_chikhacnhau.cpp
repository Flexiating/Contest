// Sai: chỉ đòi hỏi ba đội trưởng có nhãn khác nhau, không xét các học sinh khác trong nhóm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;

    vector<long long> dem(n + 1, 0);

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        dem[x]++;
    }

    // e1, e2, e3: số cách chọn 1, 2, 3 người có nhãn khác nhau
    long long e1 = 0, e2 = 0, e3 = 0;

    for (long long d : dem) {
        e3 += e2 * d;
        e2 += e1 * d;
        e1 += d;
    }

    cout << e3 << endl;

    return 0;
}
