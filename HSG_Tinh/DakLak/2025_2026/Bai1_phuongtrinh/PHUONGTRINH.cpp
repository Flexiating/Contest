// Phương trình - xét các trường hợp, O(1)

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    cin >> a >> b;

    if (a != 0) {
        cout << "NDN" << endl;
    } else if (b != 0) {
        cout << "VN" << endl;
    } else {
        cout << "VSN" << endl;
    }

    return 0;
}
