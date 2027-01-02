// SAI: dùng int cho tổng, bị tràn số khi N và C lớn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> b(n);
    vector<pair<int, int>> cay(n);

    for (int &x : b) cin >> x;

    for (int i = 0; i < n; i++) {
        cin >> cay[i].first;
        cay[i].second = b[i];
    }

    sort(cay.begin(), cay.end());

    vector<int> soCay(m + 1, 0), tongLoai(m + 1, 0);
    int tong = 0, dapAn = 0;

    for (int i = 0; i < n; i++) {
        auto [c, l] = cay[i];

        dapAn += c * (i - soCay[l]) - (tong - tongLoai[l]);

        tong += c;
        tongLoai[l] += c;
        soCay[l]++;
    }

    cout << dapAn << '\n';
}
