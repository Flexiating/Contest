// Phát quà - lời giải trâu O(N^2): sắp xếp chèn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a;

    for (int i = 0, x; i < n; i++) {
        cin >> x;

        int j = a.size();
        a.push_back(x);

        while (j > 0 && a[j - 1] > a[j]) {
            swap(a[j - 1], a[j]);
            j--;
        }
    }

    int dem = 0;
    for (int i = 0; i < n; i++) dem += a[i] == i + 1;

    cout << dem << '\n';
}
