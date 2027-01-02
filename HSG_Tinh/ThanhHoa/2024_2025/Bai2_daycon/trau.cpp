// Trâu: thử mọi cách chia các phần tử vào các dãy con rồi kiểm tra đủ ba điều kiện.

#include <bits/stdc++.h>
using namespace std;

int n, dapAn;
vector<int> a, nhom;

bool hopLe() {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nhom[i] != nhom[j]) continue;
            if (a[i] > a[j]) return false;

            for (int k = 0; k < n; k++) {
                if (a[i] < a[k] && a[k] < a[j] && nhom[k] != nhom[i]) return false;
            }
        }
    }

    return true;
}

void thu(int i, int soNhom) {
    if (soNhom >= dapAn) return;

    if (i == n) {
        if (hopLe()) dapAn = soNhom;
        return;
    }

    for (int g = 0; g <= soNhom; g++) {
        nhom[i] = g;
        thu(i + 1, max(soNhom, g + 1));
    }
}

int main() {
    cin >> n;

    a.resize(n);
    nhom.resize(n);
    for (int &x : a) cin >> x;

    dapAn = n + 1;
    thu(0, 0);

    cout << dapAn << endl;

    return 0;
}
