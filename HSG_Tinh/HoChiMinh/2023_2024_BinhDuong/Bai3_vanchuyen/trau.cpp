// Lời giải trâu: Bellman-Ford, lặp tới khi không cải thiện được nữa.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, s, t;
    scanf("%d %d %d %d", &n, &m, &s, &t);

    vector<array<long long, 3>> canh(m);
    for (auto &[a, b, c] : canh) scanf("%lld %lld %lld", &a, &b, &c);

    vector<long long> xa(n + 1, 1e18);
    xa[s] = 0;

    for (bool doi = true; doi;) {
        doi = false;

        for (auto [a, b, c] : canh) {
            if (xa[a] + c < xa[b]) xa[b] = xa[a] + c, doi = true;
            if (xa[b] + c < xa[a]) xa[a] = xa[b] + c, doi = true;
        }
    }

    printf("%lld\n", xa[t]);

    return 0;
}
