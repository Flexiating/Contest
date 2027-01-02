// Hoán vị - cây chỉ số nhị phân, xử lí câu hỏi theo thứ tự, O((k + n) log k)
//
// Thứ tự của hoán vị p là 1 + tổng nhoHon[i] * (k - i)!, với nhoHon[i] là số vị trí j > i có
// p[j] < p[i]. Gọi x = p[a], y = p[b]. Khi đổi chỗ hai vị trí a < b, chỉ các số hạng sau thay đổi:
//   - vị trí a nhận giá trị y: nhoHon mới = (số j > a có p[j] < y) + (1 nếu x < y);
//   - vị trí b nhận giá trị x: nhoHon mới = (số j > b có p[j] < x);
//   - vị trí i ở giữa a và b: nhoHon tăng 1 nếu x < p[i] < y, giảm 1 nếu y < p[i] < x.
//
// Mọi thứ cần tính đều có dạng "xét các vị trí j > i có giá trị trong một khoảng", nên duyệt i từ
// phải sang trái và dùng hai cây: một cây đếm số vị trí, một cây cộng các giai thừa (k - j)!.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

struct Cay {
    vector<long long> t;
    Cay(int n) : t(n + 1, 0) {}

    void cong(int i, long long x) {
        for (; i < (int)t.size(); i += i & -i) t[i] = (t[i] + x) % MOD;
    }

    long long tong(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s % MOD;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k, n;
    cin >> k >> n;

    vector<int> p(k + 1);
    for (int i = 1; i <= k; i++) cin >> p[i];

    vector<long long> giaiThua(k + 1, 1);
    for (int i = 1; i <= k; i++) giaiThua[i] = giaiThua[i - 1] * i % MOD;

    vector<int> a(n), b(n);
    vector<vector<int>> dauA(k + 1), dauB(k + 1);

    for (int i = 0; i < n; i++) {
        cin >> a[i] >> b[i];
        dauA[a[i]].push_back(i);
        dauB[b[i]].push_back(i);
    }

    Cay dem(k), trongSo(k);
    vector<long long> nhoHon(k + 1), doi(n, 0);
    long long thuTu = 1;

    for (int i = k; i >= 1; i--) {
        // Lúc này hai cây chứa đúng các vị trí j > i.
        nhoHon[i] = dem.tong(p[i] - 1);
        thuTu = (thuTu + nhoHon[i] * giaiThua[k - i]) % MOD;

        for (int c : dauB[i]) {
            long long moi = dem.tong(p[a[c]] - 1);
            doi[c] += (moi - nhoHon[i]) * giaiThua[k - i] % MOD;
        }

        // Tổng giai thừa của các vị trí giữa a và b có giá trị giữa x và y, tính bằng hiệu hai
        // thời điểm: trước khi thêm vị trí b - 1 và sau khi đã thêm vị trí a + 1.
        auto khoang = [&](int c) {
            int x = p[a[c]], y = p[b[c]];
            long long s = trongSo.tong(max(x, y) - 1) - trongSo.tong(min(x, y));
            return x < y ? s : -s;
        };

        for (int c : dauA[i]) {
            int x = p[i], y = p[b[c]];
            long long moi = dem.tong(y - 1) + (x < y);
            doi[c] += (moi - nhoHon[i]) * giaiThua[k - i] % MOD;
            doi[c] += khoang(c);
        }

        dem.cong(p[i], 1);
        trongSo.cong(p[i], giaiThua[k - i]);

        for (int c : dauB[i]) doi[c] -= khoang(c);
    }

    for (int i = 0; i < n; i++) cout << ((thuTu + doi[i]) % MOD + MOD) % MOD << '\n';

    return 0;
}
