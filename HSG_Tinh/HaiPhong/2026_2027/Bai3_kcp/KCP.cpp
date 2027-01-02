// Số K-chính phương - liệt kê tổng tập con, sinh mọi số K-chính phương
//
// Bước 1: tìm mọi tổng tập con.
//   - N <= 20: liệt kê 2^N tổng.
//   - N > 20: tổng cả dãy không quá 10^6 nên dùng quy hoạch động trên bitset.
//
// Bước 2: sinh các số K-chính phương không quá tổng cả dãy. Với mỗi số đầu x, cộng dần
// x^2, (x+1)^2, ... Có khoảng 3 triệu số khi tổng bằng 10^9.
//
// Bước 3: sắp hai danh sách, đi từ lớn xuống để tìm số chung lớn nhất.

#include <bits/stdc++.h>
using namespace std;

const int TONG_NHO = 1000000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    long long ca = accumulate(a.begin(), a.end(), 0LL);
    vector<long long> tong;

    if (n <= 20) {
        tong = {0};

        for (long long x : a) {
            int cu = tong.size();
            for (int i = 0; i < cu; i++) tong.push_back(tong[i] + x);
        }
    } else {
        static bitset<TONG_NHO + 1> duoc;
        duoc[0] = true;

        for (long long x : a) duoc |= duoc << x;

        for (int s = 0; s <= TONG_NHO; s++)
            if (duoc[s]) tong.push_back(s);
    }

    vector<long long> chinhPhuong;

    for (long long x = 1; x * x <= ca; x++) {
        long long s = 0;

        for (long long y = x; y < x + k; y++) {
            s += y * y;
            if (s > ca) break;
            chinhPhuong.push_back(s);
        }
    }

    sort(tong.begin(), tong.end());
    sort(chinhPhuong.begin(), chinhPhuong.end());

    int i = (int)tong.size() - 1, j = (int)chinhPhuong.size() - 1;

    while (i >= 0 && j >= 0 && tong[i] != chinhPhuong[j]) {
        if (tong[i] > chinhPhuong[j])
            i--;
        else
            j--;
    }

    cout << (i >= 0 && j >= 0 ? tong[i] : 0) << endl;

    return 0;
}
