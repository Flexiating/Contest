// Sai: bỏ qua các ngày có nhiệt độ bằng nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 1), lanh, nong;
    long long dapAn = 0;

    for (int r = 1; r <= n; r++) {
        cin >> a[r];

        while (!lanh.empty() && a[lanh.back()] >= a[r]) lanh.pop_back();
        lanh.push_back(r);

        while (!nong.empty() && a[nong.back()] < a[r]) nong.pop_back();
        int chan = nong.empty() ? 0 : nong.back();
        nong.push_back(r);

        dapAn += lanh.end() - upper_bound(lanh.begin(), lanh.end(), chan);
    }

    cout << dapAn << endl;

    return 0;
}
