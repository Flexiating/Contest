// SAI: quên rằng 0 cũng là số Fibonacci.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<long long, long long> g;
    g[0] = 1;
    long long s = 0, c = 0, a;
    while (n--) {
        cin >> a;
        s += a, c = 0;
        for (long long x = 1, y = 2; x <= s; swap(x, y), y += x) {
            auto it = g.find(s - x);
            if (it != g.end()) c += it->second;
        }
        g[s] = (g[s] + c) % 1000000007;
    }
    cout << c % 1000000007 << '\n';
}
