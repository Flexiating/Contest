// Lời giải trâu: từ mỗi toà nhà, thử mọi lần nhảy hợp lệ.

#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> h;

int thu(int i) {
    int totNhat = 0;

    for (int huong : {-1, 1}) {
        int caoNhat = h[i];

        for (int j = i + huong; j >= 0 && j < n; j += huong) {
            if (h[j] > caoNhat) {
                totNhat = max(totNhat, thu(j));
                caoNhat = h[j];
            }
        }
    }

    return totNhat + 1;
}

int main() {
    cin >> n;

    h.resize(n);
    for (int &x : h) cin >> x;

    int dapAn = 0;
    for (int i = 0; i < n; i++) dapAn = max(dapAn, thu(i));

    cout << dapAn << endl;

    return 0;
}
