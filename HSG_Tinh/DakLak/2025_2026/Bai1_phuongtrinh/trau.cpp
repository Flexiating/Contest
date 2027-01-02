// Cách khác để đối chiếu: đọc hai số dưới dạng xâu rồi so sánh với "0".

#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b;
    cin >> a >> b;

    bool a0 = a == "0";
    bool b0 = b == "0";

    cout << (!a0 ? "NDN" : b0 ? "VSN" : "VN") << endl;

    return 0;
}
