// Trâu: với mỗi câu hỏi, kéo dài từng đoạn và kiểm tra bằng ước chung lớn nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    while (q--) {
        int l, r, dem = 1;
        cin >> l >> r;
        for (int i = l, dau = l; i <= r; i++) {
            for (int j = dau; j < i; j++) {
                if (__gcd(a[i], a[j]) > 1) {
                    dem++, dau = i;
                    break;
                }
            }
        }
        cout << dem << '\n';
    }
    return 0;
}
