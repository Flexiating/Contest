// Năng lượng - O(N * số ước)
//
// Gọi w(x) là số thừa số nguyên tố của x, tính cả lặp. Từ a tới b cần bỏ các thừa
// số không thuộc ước chung lớn nhất g rồi thêm các thừa số còn thiếu:
//     f(a, b) = w(a) + w(b) - 2 * w(g).
//
// Nếu thay g bằng một ước chung d bất kì thì chỉ được số lớn hơn hoặc bằng. Vậy
// với mỗi d, giữ hai phần tử chia hết cho d có (w, chỉ số) nhỏ nhất; với a_i thì
// xét mọi ước d của a_i và lấy phần tử tốt nhất khác i.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1'000'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> uocNguyenTo(MAX + 1, 0);

    for (int i = 2; i <= MAX; i++) {
        if (uocNguyenTo[i] != 0) continue;

        for (int j = i; j <= MAX; j += i) uocNguyenTo[j] = i;
    }

    vector<int> w(MAX + 1, 0);
    for (int i = 2; i <= MAX; i++) w[i] = w[i / uocNguyenTo[i]] + 1;

    int n;
    cin >> n;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    auto timUoc = [&](int x) {
        vector<int> uoc = {1};

        while (x > 1) {
            int p = uocNguyenTo[x], coSan = uoc.size(), luyThua = 1;

            while (x % p == 0) {
                x /= p;
                luyThua *= p;

                for (int i = 0; i < coSan; i++) uoc.push_back(uoc[i] * luyThua);
            }
        }

        return uoc;
    };

    // Hai chỉ số tốt nhất trong các phần tử chia hết cho d; 0 nghĩa là chưa có.
    vector<int> nhat(MAX + 1, 0), nhi(MAX + 1, 0);

    auto totHon = [&](int i, int j) {
        if (j == 0) return true;
        return make_pair(w[a[i]], i) < make_pair(w[a[j]], j);
    };

    for (int i = 1; i <= n; i++) {
        for (int d : timUoc(a[i])) {
            if (totHon(i, nhat[d])) {
                nhi[d] = nhat[d];
                nhat[d] = i;
            } else if (totHon(i, nhi[d])) {
                nhi[d] = i;
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        pair<int, int> dapAn = {INT_MAX, 0};

        for (int d : timUoc(a[i])) {
            int j = (nhat[d] == i ? nhi[d] : nhat[d]);

            if (j != 0) dapAn = min(dapAn, {w[a[i]] + w[a[j]] - 2 * w[d], j});
        }

        cout << dapAn.first << ' ' << dapAn.second << '\n';
    }

    return 0;
}
