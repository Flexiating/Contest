// Sai: khi nhiều vị trí phía sau có cùng giá trị nhỏ nhất thì lấy vị trí gần nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, conLai;
    cin >> n >> conLai;

    vector<int> x(n);
    set<pair<int, int>> phiaSau;

    for (int i = 0; i < n; i++) {
        cin >> x[i];
        phiaSau.insert({x[i], i});
    }

    priority_queue<int, vector<int>, greater<int>> dangCam;
    vector<bool> datTruoc(n, false);

    auto mangLen = [&]() {
        auto [giaTri, viTri] = *phiaSau.begin();
        phiaSau.erase(phiaSau.begin());
        datTruoc[viTri] = true;
        conLai--;

        return giaTri;
    };

    for (int i = 0; i < n; i++) {
        phiaSau.erase({x[i], i});

        int cam = dangCam.empty() ? INT_MAX : dangCam.top();
        int sau = phiaSau.empty() ? INT_MAX : phiaSau.begin()->first;

        if (datTruoc[i]) {
            if (sau < cam && conLai >= 1) {
                x[i] = mangLen();
            } else {
                x[i] = cam;
                dangCam.pop();
            }
        } else if (sau < cam && sau < x[i] && conLai >= 2) {
            conLai--;
            dangCam.push(x[i]);
            x[i] = mangLen();
        } else if (cam < x[i] && conLai >= 1) {
            conLai--;
            dangCam.pop();
            dangCam.push(x[i]);
            x[i] = cam;
        }
    }

    for (int i = 0; i < n; i++) cout << x[i] << " \n"[i == n - 1];

    return 0;
}
