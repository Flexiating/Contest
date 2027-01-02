// Số báo danh - cách khác: tìm tiền tố đúng dài nhất bằng biểu thức chính quy.

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    getline(cin, s);

    const vector<string> manh = {"[A-Z]", "[A-Z]", "-", "[0-9]", "[0-9]", "[0-9]", "\\.", "[0-9]", "[0-9]"};

    string bieuThuc;
    int dung = 0;

    for (int i = 0; i < 9 && i < (int) s.size(); i++) {
        bieuThuc += manh[i];

        if (!regex_match(s.substr(0, i + 1), regex(bieuThuc))) break;

        dung++;
    }

    cout << (dung == 9 && s.size() == 9 ? 0 : dung + 1) << '\n';

    return 0;
}
