// Xâu đặc biệt - O(N)
//
// Cắt S thành các khúc chỉ gồm nguyên âm hoặc chỉ gồm phụ âm. Xâu con đặc
// biệt có mọi nguyên âm nằm về một phía, nên nó nằm vắt qua đúng một ranh
// giới giữa hai khúc liền nhau: i kí tự cuối của khúc trái và j kí tự đầu
// của khúc phải (i, j >= 1).
//
// Với mỗi ranh giới, gọi X là tổng mã phần nguyên âm, Y là tổng mã phần phụ
// âm. Khi phần phụ âm dài ra, Y tăng, nên khoảng độ dài phần nguyên âm có
// Y <= X <= Y + K trượt về một phía: dùng hai con trỏ.

#include <bits/stdc++.h>
using namespace std;

bool laNguyenAm(char c) {
    return string("aeiou").find(c) != string::npos;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    long long k;
    cin >> s >> k;

    int n = s.size();

    // tong[i]: tổng mã ASCII của i kí tự đầu
    vector<long long> tong(n + 1, 0);
    for (int i = 0; i < n; i++) tong[i + 1] = tong[i] + s[i];

    vector<int> ranhGioi = {0};

    for (int i = 1; i < n; i++) {
        if (laNguyenAm(s[i]) != laNguyenAm(s[i - 1])) ranhGioi.push_back(i);
    }

    ranhGioi.push_back(n);

    long long dapAn = 0;

    for (size_t t = 1; t + 1 < ranhGioi.size(); t++) {
        int giua = ranhGioi[t];
        int daiTrai = giua - ranhGioi[t - 1];
        int daiPhai = ranhGioi[t + 1] - giua;

        bool nguyenAmBenTrai = laNguyenAm(s[giua - 1]);

        // Tổng mã của d kí tự sát ranh giới, về phía nguyên âm / phụ âm.
        auto tongTrai = [&](int d) { return tong[giua] - tong[giua - d]; };
        auto tongPhai = [&](int d) { return tong[giua + d] - tong[giua]; };

        int daiNguyenAm = (nguyenAmBenTrai ? daiTrai : daiPhai);
        int daiPhuAm    = (nguyenAmBenTrai ? daiPhai : daiTrai);

        auto X = [&](int d) { return nguyenAmBenTrai ? tongTrai(d) : tongPhai(d); };
        auto Y = [&](int d) { return nguyenAmBenTrai ? tongPhai(d) : tongTrai(d); };

        int nho = 1;   // độ dài nhỏ nhất có X >= Y
        int lon = 0;   // độ dài lớn nhất có X <= Y + K

        for (int d = 1; d <= daiPhuAm; d++) {
            long long y = Y(d);

            while (nho <= daiNguyenAm && X(nho) < y) nho++;
            while (lon < daiNguyenAm && X(lon + 1) <= y + k) lon++;

            if (nho > daiNguyenAm) break;

            dapAn += max(0, lon - nho + 1);
        }
    }

    cout << dapAn << '\n';

    return 0;
}
