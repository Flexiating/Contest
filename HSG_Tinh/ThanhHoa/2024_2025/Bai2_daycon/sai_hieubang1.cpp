// Sai: chỉ nối hai số hơn kém nhau đúng 1, nên hỏng khi các giá trị không liền nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    map<int, int> viTri;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        viTri[x] = i;
    }

    int dapAn = 0;

    for (auto [x, i] : viTri) {
        auto it = viTri.find(x - 1);
        if (it == viTri.end() || it->second > i) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
