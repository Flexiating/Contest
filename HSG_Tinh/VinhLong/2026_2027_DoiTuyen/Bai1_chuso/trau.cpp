// Giải mã tín hiệu - lời giải trâu O(N): bỏ hết các thừa số 2 và 5 rồi nhân lại số 2 thừa.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long k = 0;
    int t = 1;
    for (int i = 1; i <= n; i++) {
        int x = i;
        while (x % 2 == 0) x /= 2, k++;
        while (x % 5 == 0) x /= 5, k--;
        t = t * (x % 10) % 10;
    }
    while (k-- > 0) t = t * 2 % 10;
    cout << t << '\n';
}
