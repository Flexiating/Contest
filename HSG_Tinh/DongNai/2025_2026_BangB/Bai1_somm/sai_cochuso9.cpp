// SAI: kiểm tra có chữ số 9 ở bất kì đâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    cout << (s.find('9') != string::npos) << '\n';
}
