// SAI: bỏ qua luật bước sau không dài hơn bước trước, chỉ né các số âm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long t = 0;
    for (int i = 1, x; i <= n; i++) {
        cin >> x;
        if (i == 1 || i == n || x > 0) t += x;
    }
    cout << t << '\n';
}
