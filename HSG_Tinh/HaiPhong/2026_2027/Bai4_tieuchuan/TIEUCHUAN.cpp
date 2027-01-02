// Dãy tiêu chuẩn - sàng trên đoạn và hai hàng đợi đơn điệu
//
// Các số nằm trong một đoạn dài không quá 10^6 + 1, nên dùng sàng để tính tổng ước của mọi
// số trong đoạn: nếu x = p^a * q^b * ... thì tổng ước là (1 + p + ... + p^a)(1 + q + ...)...
// Trừ đi chính x thì được tổng các ước nhỏ hơn x.
//
// Phần còn lại: tìm đoạn dài nhất có (lớn nhất - nhỏ nhất) <= M, dùng hai con trỏ và hai
// hàng đợi đơn điệu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long m;
    cin >> n >> m;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    int nho = *min_element(a.begin(), a.end());
    int lon = *max_element(a.begin(), a.end());

    vector<int> conLai(lon - nho + 1);
    vector<long long> tongUoc(lon - nho + 1, 1);
    iota(conLai.begin(), conLai.end(), nho);

    int can = sqrt((double)lon) + 1;
    vector<bool> hopSo(can + 1, false);

    for (int p = 2; p <= can; p++) {
        if (hopSo[p]) continue;

        for (long long x = 1LL * p * p; x <= can; x += p) hopSo[x] = true;

        for (long long x = (nho + p - 1LL) / p * p; x <= lon; x += p) {
            int i = x - nho;
            long long tong = 1;

            while (conLai[i] % p == 0) {
                conLai[i] /= p;
                tong = tong * p + 1;
            }

            tongUoc[i] *= tong;
        }
    }

    vector<long long> f(n);

    for (int i = 0; i < n; i++) {
        int j = a[i] - nho;
        long long tong = tongUoc[j];

        if (conLai[j] > 1) tong *= conLai[j] + 1LL;

        f[i] = tong - a[i];
    }

    deque<int> tang, giam;    // đầu hàng lần lượt là vị trí nhỏ nhất và lớn nhất
    int trai = 0, dapAn = 0;

    for (int phai = 0; phai < n; phai++) {
        while (!tang.empty() && f[tang.back()] >= f[phai]) tang.pop_back();
        while (!giam.empty() && f[giam.back()] <= f[phai]) giam.pop_back();

        tang.push_back(phai);
        giam.push_back(phai);

        while (f[giam.front()] - f[tang.front()] > m) {
            trai++;
            if (tang.front() < trai) tang.pop_front();
            if (giam.front() < trai) giam.pop_front();
        }

        dapAn = max(dapAn, phai - trai + 1);
    }

    cout << dapAn << endl;

    return 0;
}
