// Nhận diện - lời giải trâu O(N^2): với mỗi i, đi sang phải và giữ robot cao nhất ở giữa.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> h(n);
    for (int &x : h) cin >> x;

    long long dem = 0;

    for (int i = 0; i < n; i++) {
        int giua = 0;

        for (int j = i + 1; j < n; j++) {
            dem += giua <= min(h[i], h[j]);
            giua = max(giua, h[j]);
        }
    }

    cout << dem << '\n';
}
