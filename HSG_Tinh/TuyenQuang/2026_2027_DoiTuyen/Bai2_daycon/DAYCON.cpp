// Dãy con - quy hoạch động theo ước nguyên tố, O(n * số nguyên tố dưới 31623) trong trường hợp xấu nhất
//
// Gọi tot[p] là tổng lớn nhất của một dãy con mà phần tử cuối chia hết cho số nguyên tố p. Khi xét a, lấy giá trị lớn nhất của tot[p]
// trên mọi ước nguyên tố p của a rồi cộng a, sau đó cập nhật lại cho mọi ước nguyên tố của a.
//
// Phân tích a bằng cách chia thử cho các số nguyên tố p có p * p <= a. Một số không quá 10^9 có nhiều nhất 9 ước nguyên tố.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const unsigned CAN = 31623;
    vector<bool> laHopSo(CAN + 1, false);
    vector<unsigned> nguyenTo;
    for (unsigned i = 2; i <= CAN; i++) {
        if (laHopSo[i]) continue;
        nguyenTo.push_back(i);
        for (unsigned j = i * i; j <= CAN; j += i) laHopSo[j] = true;
    }

    int n;
    cin >> n;

    unordered_map<unsigned, long long> tot;
    unordered_map<unsigned, vector<unsigned>> daPhanTich;   // tránh phân tích lại các số lặp lại
    long long ketQua = 0;

    while (n--) {
        unsigned a;
        cin >> a;

        vector<unsigned> &uoc = daPhanTich[a];
        if (uoc.empty() && a > 1) {
            unsigned x = a;
            for (unsigned p : nguyenTo) {
                if (p * p > x) break;
                if (x % p != 0) continue;

                uoc.push_back(p);
                while (x % p == 0) x /= p;
            }
            if (x > 1) uoc.push_back(x);
        }

        long long f = 0;
        for (unsigned p : uoc) f = max(f, tot[p]);
        f += a;

        for (unsigned p : uoc) tot[p] = f;
        ketQua = max(ketQua, f);
    }

    cout << ketQua << '\n';

    return 0;
}
