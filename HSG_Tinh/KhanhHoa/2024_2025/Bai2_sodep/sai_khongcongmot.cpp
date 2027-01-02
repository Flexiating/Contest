// Sai: đổi thẳng K ra hệ nhị phân, quên rằng các số đẹp có độ dài khác nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k;
    cin >> k;
    k--;

    string s;

    do {
        s += k % 2 == 0 ? '5' : '8';
        k /= 2;
    } while (k > 0);

    reverse(s.begin(), s.end());

    cout << s << endl;

    return 0;
}
