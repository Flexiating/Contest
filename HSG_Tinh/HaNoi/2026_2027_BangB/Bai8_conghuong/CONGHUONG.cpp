// Cộng hưởng - O((N + Q * log A) log N)
//
// Dùng mảng hiệu D[i] = A[i] - A[i-1]. Cộng X vào đoạn [L, R] chỉ đổi D[L]
// và D[R+1]. Ta có
//     gcd(A[l..r]) = gcd(A[l], D[l+1], ..., D[r]).
// Cây Fenwick cho A[l], cây phân đoạn giữ gcd của mảng hiệu.
//
// Bỏ phần tử i mà gcd(A[L..i]) = gcd(A[L..i-1]) thì kết quả vẫn là gcd của
// cả đoạn, không lợi gì. Vậy chỉ cần thử bỏ A[L] và các vị trí làm gcd tiền
// tố giảm. Mỗi lần giảm thì gcd chia ít nhất cho 2, nên số vị trí này là
// O(log A). Cây phân đoạn tìm vị trí giảm tiếp theo.

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, q;
long long fenwick[N];
long long cay[4 * N];
long long d[N];

long long uocChung(long long a, long long b) {
    a = llabs(a);
    b = llabs(b);

    while (b) {
        long long r = a % b;
        a = b;
        b = r;
    }

    return a;
}

void dung(int nut, int l, int r) {
    if (l == r) {
        cay[nut] = llabs(d[l]);
        return;
    }

    int giua = (l + r) / 2;

    dung(2 * nut, l, giua);
    dung(2 * nut + 1, giua + 1, r);

    cay[nut] = uocChung(cay[2 * nut], cay[2 * nut + 1]);
}

void sua(int nut, int l, int r, int i) {
    if (l == r) {
        cay[nut] = llabs(d[l]);
        return;
    }

    int giua = (l + r) / 2;

    if (i <= giua) sua(2 * nut, l, giua, i);
    else           sua(2 * nut + 1, giua + 1, r, i);

    cay[nut] = uocChung(cay[2 * nut], cay[2 * nut + 1]);
}

// gcd của g và D[u..v]
void lay(int nut, int l, int r, int u, int v, long long &g) {
    if (u > v || v < l || r < u || g == 1) return;

    if (u <= l && r <= v) {
        g = uocChung(cay[nut], g);
        return;
    }

    int giua = (l + r) / 2;

    lay(2 * nut, l, giua, u, v, g);
    lay(2 * nut + 1, giua + 1, r, u, v, g);
}

// Vị trí đầu tiên trong [u, v] có D không chia hết cho g, hoặc -1.
int timGiam(int nut, int l, int r, int u, int v, long long g) {
    if (v < l || r < u || cay[nut] % g == 0) return -1;
    if (l == r) return l;

    int giua = (l + r) / 2;
    int trai = timGiam(2 * nut, l, giua, u, v, g);

    if (trai != -1) return trai;

    return timGiam(2 * nut + 1, giua + 1, r, u, v, g);
}

void congHieu(int i, long long x) {
    if (i > n) return;

    d[i] += x;
    sua(1, 1, n, i);

    for (; i <= n; i += i & -i) fenwick[i] += x;
}

long long giaTri(int i) {
    long long tong = 0;

    for (; i > 0; i -= i & -i) tong += fenwick[i];

    return tong;
}

long long traLoi(int l, int r) {
    if (l == r) return giaTri(l);

    // giam[k]: vị trí làm gcd giảm; truoc[k]: gcd của đoạn trước vị trí đó
    vector<int> giam = {l};
    vector<long long> truoc = {0};

    long long g = giaTri(l);

    for (int i = l + 1; i <= r && g > 1; i++) {
        i = timGiam(1, 1, n, i, r, g);

        if (i == -1) break;

        giam.push_back(i);
        truoc.push_back(g);

        g = uocChung(d[i], g);
    }

    // g là gcd của cả đoạn (không bỏ phần tử nào)
    long long totNhat = g;

    // Đi từ phải sang, hieu = gcd(D[i+2..r]) được nối dài dần.
    long long hieu = 0;
    int daTinh = r + 1;

    for (int k = (int) giam.size() - 1; k >= 0; k--) {
        int i = giam[k];

        if (i == r) {
            totNhat = max(totNhat, truoc[k]);
            continue;
        }

        lay(1, 1, n, i + 2, daTinh - 1, hieu);
        daTinh = min(daTinh, i + 2);

        long long phanSau = uocChung(giaTri(i + 1), hieu);

        totNhat = max(totNhat, uocChung(phanSau, truoc[k]));
    }

    return totNhat;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;

    long long cu = 0;

    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;

        d[i] = a - cu;
        cu = a;
    }

    for (int i = 1; i <= n; i++) {
        fenwick[i] += d[i];

        int cha = i + (i & -i);
        if (cha <= n) fenwick[cha] += fenwick[i];
    }

    dung(1, 1, n);

    while (q--) {
        int loai, l, r;
        cin >> loai >> l >> r;

        if (loai == 1) {
            long long x;
            cin >> x;

            congHieu(l, x);
            congHieu(r + 1, -x);
        } else {
            cout << traLoi(l, r) << '\n';
        }
    }

    return 0;
}
