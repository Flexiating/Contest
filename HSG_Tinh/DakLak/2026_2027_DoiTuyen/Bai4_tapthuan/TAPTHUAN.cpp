// Tập thuần - với mỗi giá trị, đếm số phần tử là ước của nó
//
// Nếu M là số lớn nhất của tập thì mọi phần tử đều là ước của M, và nên lấy tất cả các ước của
// M có trong dãy. Vậy kết quả là max theo M của số phần tử là ước của M.
//
// Có hai trường hợp:
//   - Các số không quá 10^9: phân tích M ra thừa số nguyên tố rồi sinh mọi ước, tra số lần xuất
//     hiện trong bảng băm. Một số không quá 10^9 có nhiều nhất 1344 ước.
//   - Có số lớn hơn 10^9 (khi đó n không quá 10^4): thử chia từng cặp giá trị khác nhau.

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int CO = 1 << 19;
vector<ll> khoa(CO, 0);
vector<int> soLan(CO, 0);

int viTri(ll x) {
    int i = (unsigned long long)x * 11400714819323198485ULL >> 45;
    while (khoa[i] != 0 && khoa[i] != x) i = (i + 1) & (CO - 1);
    return i;
}

ll luyThua(ll a, ll k, ll mod) {
    ll kq = 1;

    for (a %= mod; k > 0; k /= 2) {
        if (k % 2) kq = kq * a % mod;
        a = a * a % mod;
    }

    return kq;
}

// Kiểm tra Miller - Rabin, đúng với mọi x tới 10^9.
bool laNguyenTo(ll x) {
    if (x < 2) return false;

    for (ll p : {2, 3, 5, 7})
        if (x % p == 0) return x == p;

    ll le = x - 1;
    int mu = 0;

    while (le % 2 == 0) {
        le /= 2;
        mu++;
    }

    for (ll a : {2, 3, 5, 7}) {
        ll y = luyThua(a, le, x);
        bool duoc = y == 1 || y == x - 1;

        for (int i = 1; i < mu && !duoc; i++) {
            y = y * y % x;
            duoc = y == x - 1;
        }

        if (!duoc) return false;
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> a(n);
    for (ll &x : a) cin >> x;

    sort(a.begin(), a.end());

    vector<ll> giaTri = a;
    giaTri.erase(unique(giaTri.begin(), giaTri.end()), giaTri.end());

    for (ll x : a) {
        int i = viTri(x);
        khoa[i] = x;
        soLan[i]++;
    }

    int dapAn = 0;

    if (a.back() > 1000000000) {
        vector<int> so(giaTri.size());
        for (size_t i = 0; i < giaTri.size(); i++) so[i] = soLan[viTri(giaTri[i])];

        for (size_t i = 0; i < giaTri.size(); i++) {
            int dem = so[i];

            for (size_t j = 0; j < i && giaTri[j] * 2 <= giaTri[i]; j++)
                if (giaTri[i] % giaTri[j] == 0) dem += so[j];

            dapAn = max(dapAn, dem);
        }

        cout << dapAn << endl;
        return 0;
    }

    vector<unsigned> nguyenTo;
    vector<bool> hopSo(31700, false);

    for (int p = 2; p < 31700; p++) {
        if (hopSo[p]) continue;

        nguyenTo.push_back(p);
        for (int j = 2 * p; j < 31700; j += p) hopSo[j] = true;
    }

    vector<ll> uoc;

    for (ll x : giaTri) {
        unsigned con = x;
        uoc.assign(1, 1);

        auto themThuaSo = [&](ll p, int mu) {
            size_t cu = uoc.size();
            ll luy = 1;

            for (int k = 1; k <= mu; k++) {
                luy *= p;
                for (size_t i = 0; i < cu; i++) uoc.push_back(uoc[i] * luy);
            }
        };

        for (size_t k = 0; k < nguyenTo.size() && nguyenTo[k] * nguyenTo[k] <= con; k++) {
            unsigned p = nguyenTo[k];

            // Phần còn lại không có ước nhỏ: nếu là số nguyên tố thì dừng sớm.
            if (p == 211 && laNguyenTo(con)) break;
            if (con % p) continue;

            int mu = 0;

            while (con % p == 0) {
                con /= p;
                mu++;
            }

            themThuaSo(p, mu);
        }

        if (con > 1) themThuaSo(con, 1);

        int dem = 0;
        for (ll d : uoc) dem += soLan[viTri(d)];

        dapAn = max(dapAn, dem);
    }

    cout << dapAn << endl;

    return 0;
}
