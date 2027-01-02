// Trâu: sinh lần lượt các số đẹp, số sau lấy từ số trước thêm một chữ số vào cuối.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k;
    cin >> k;

    queue<string> hangDoi;
    hangDoi.push("5");
    hangDoi.push("8");

    while (--k) {
        string s = hangDoi.front();
        hangDoi.pop();

        hangDoi.push(s + "5");
        hangDoi.push(s + "8");
    }

    cout << hangDoi.front() << endl;

    return 0;
}
