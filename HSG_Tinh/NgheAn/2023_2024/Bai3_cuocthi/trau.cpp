// Trâu: duyệt lại mọi tình nguyện viên cho từng câu hỏi, O(NQ)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> x(n);
    for (int &v : x) cin >> v;

    while (q--) {
        int a, b, dem = 0;
        cin >> a >> b;
        for (int v : x) dem += a <= v && v <= b;
        cout << dem << '\n';
    }

    return 0;
}
