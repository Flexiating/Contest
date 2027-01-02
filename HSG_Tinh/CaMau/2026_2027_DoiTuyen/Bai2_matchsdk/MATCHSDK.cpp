// Tìm kiếm xâu - O(|T| + |P|)
//
// Với mỗi vị trí s, hàm Z cho biết P và đoạn của T bắt đầu ở s giống nhau bao
// nhiêu kí tự tính từ đầu; làm trên hai xâu đảo ngược thì biết giống bao nhiêu kí
// tự tính từ cuối. Từ đó có chỗ khác đầu tiên i và chỗ khác cuối cùng j.
//
// Vị trí s thoả mãn khi j - i = K và phần nằm giữa i và j giống nhau; phần giữa
// được so bằng mã băm.

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

const ull MOD = (1ULL << 61) - 1;

ull nhan(ull a, ull b) { return (__int128) a * b % MOD; }

vector<int> hamZ(const string &s) {
    int n = s.size(), l = 0, r = 0;
    vector<int> z(n, 0);

    for (int i = 1; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);

        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;

        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }

    return z;
}

vector<ull> bangBam(const string &s, ull coSo) {
    vector<ull> h(s.size() + 1, 0);

    for (size_t i = 0; i < s.size(); i++) h[i + 1] = (nhan(h[i], coSo) + s[i]) % MOD;

    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string t, p;
    int k;
    cin >> t >> p >> k;

    int n = t.size(), m = p.size();
    vector<int> dapAn;

    if (m <= n) {
        vector<int> xuoi = hamZ(p + "#" + t);

        string tDao(t.rbegin(), t.rend()), pDao(p.rbegin(), p.rend());
        vector<int> nguoc = hamZ(pDao + "#" + tDao);

        mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
        ull coSo = rng() % (MOD - 1000) + 500;

        vector<ull> bamT = bangBam(t, coSo), bamP = bangBam(p, coSo);

        ull luyThua = 1;   // coSo mũ (K - 1), với K - 1 là độ dài phần giữa
        for (int i = 1; i < k; i++) luyThua = nhan(luyThua, coSo);

        auto lay = [&](const vector<ull> &h, int dau) {   // mã băm của K - 1 kí tự từ dau
            return (h[dau + k - 1] + MOD - nhan(h[dau], luyThua)) % MOD;
        };

        for (int s = 0; s + m <= n; s++) {
            int i = xuoi[m + 1 + s];
            if (i == m) continue;   // giống hoàn toàn

            int j = m - 1 - nguoc[m + 1 + (n - s - m)];

            if (j - i == k && lay(bamT, s + i + 1) == lay(bamP, i + 1)) dapAn.push_back(s + 1);
        }
    }

    cout << dapAn.size() << '\n';

    for (size_t i = 0; i < dapAn.size(); i++) cout << dapAn[i] << " \n"[i + 1 == dapAn.size()];

    return 0;
}
