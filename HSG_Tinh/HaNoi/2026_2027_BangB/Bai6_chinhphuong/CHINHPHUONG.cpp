// Chính phương - O(K)
//
// Không cần giữ cả dãy, chỉ theo dõi một vị trí. Gọi s là số số chính
// phương không vượt quá N.
//
// Một phần tử ở vị trí p:
//   - Bước 1: nếu p = r*r thì về vị trí r. Nếu không, nó bị các số chính
//     phương lớn hơn p chen lên trước: p + (s - floor(sqrt(p))).
//   - Bước 2: nếu p = r*r thì về vị trí N - s + r. Nếu không, các số chính
//     phương nhỏ hơn p rời đi: p - floor(sqrt(p)).
//
// Câu hỏi 1: đi xuôi K vòng từ vị trí X.
// Câu hỏi 2: đi ngược K vòng từ vị trí Y.

#include <bits/stdc++.h>
using namespace std;

long long n, s;

long long can(long long x) {
    long long r = sqrtl((long double) x);

    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;

    return r;
}

// Số thứ k (tính từ 1) trong các số không phải số chính phương.
long long khongChinhPhuong(long long k) {
    long long r = can(k);

    // Giữa r*r và (r+1)*(r+1) có 2r số, lệch nhau ở nửa sau.
    if (k > r * r + r) r++;

    return k + r;
}

long long diXuoi(long long p) {
    long long r = can(p);
    p = (r * r == p ? r : p + s - r);

    r = can(p);
    p = (r * r == p ? n - s + r : p - r);

    return p;
}

long long diNguoc(long long p) {
    if (p > n - s) {
        long long r = p - (n - s);
        p = r * r;
    } else {
        p = khongChinhPhuong(p);
    }

    return p <= s ? p * p : khongChinhPhuong(p - s);
}

int main() {
    long long k, x, y;
    cin >> n >> k >> x >> y;

    s = can(n);

    for (int vong = 0; vong < k; vong++) {
        x = diXuoi(x);
        y = diNguoc(y);
    }

    cout << x << ' ' << y << '\n';

    return 0;
}
