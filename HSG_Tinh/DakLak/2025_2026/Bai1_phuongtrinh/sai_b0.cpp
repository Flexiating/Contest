// Sai: thấy b = 0 thì kết luận vô số nghiệm, quên rằng a có thể khác 0.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    cin >> a >> b;

    if (b == 0) cout << "VSN" << endl;
    else if (a == 0) cout << "VN" << endl;
    else cout << "NDN" << endl;

    return 0;
}
