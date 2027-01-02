// SAI: coi như một tài liệu có thể chia cho nhiều máy, rồi làm tròn lên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long t;
    int n;
    cin >> t >> n;

    long double tocDo = 0;

    while (n--) {
        long double a;
        cin >> a;
        tocDo += 1 / a;
    }

    cout << (long long)ceill(t / tocDo) << endl;

    return 0;
}
