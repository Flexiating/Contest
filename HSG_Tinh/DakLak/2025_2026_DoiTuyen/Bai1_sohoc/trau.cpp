// Trâu: đếm ước của mọi số từ 1 tới a bằng sàng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    while (n--) {
        long long a;
        cin >> a;

        vector<int> soUoc(a + 1, 0);
        for (long long i = 1; i <= a; i++) {
            for (long long j = i; j <= a; j += i) soUoc[j]++;
        }

        long long x = 1;
        for (long long i = 2; i <= a; i++) {
            if (soUoc[i] > soUoc[x]) x = i;
        }

        cout << x << ' ' << soUoc[x] << '\n';
    }

    return 0;
}
