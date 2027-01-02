// Giá trị đại diện - O(N log N + N log A)
//
// Một giá trị đại diện x phục vụ được mọi số trong [x - D, x + D]. Vậy với D
// cho trước, sắp xếp dãy rồi chia tham lam: mỗi nhóm bắt đầu ở số nhỏ nhất
// chưa có nhóm và lấy mọi số cách nó không quá 2D. Chặt nhị phân D nhỏ nhất
// sao cho số nhóm không quá K.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    sort(a.begin(), a.end());

    auto duNhom = [&](long long d) {
        int soNhom = 0;
        long long dau = -1;

        for (long long x : a) {
            if (soNhom == 0 || x - dau > 2 * d) {
                soNhom++;
                dau = x;
            }
        }

        return soNhom <= k;
    };

    long long thap = 0, cao = a.back();

    while (thap < cao) {
        long long giua = (thap + cao) / 2;

        if (duNhom(giua)) cao = giua;
        else              thap = giua + 1;
    }

    cout << thap << '\n';

    return 0;
}
