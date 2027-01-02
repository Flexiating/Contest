// Rừng cây - O(N log N)
//
// Lấy tổng chênh lệch của mọi cặp, trừ đi tổng chênh lệch của các cặp
// cùng loại. Với một dãy đã sắp tăng, cây thứ i (tính từ 0) đóng góp
//     c[i] * i - (tổng các cây đứng trước).

#include <bits/stdc++.h>
using namespace std;

long long tongChenhLech(vector<long long> &c) {
    sort(c.begin(), c.end());

    long long tongTruoc = 0;
    long long ketQua = 0;

    for (size_t i = 0; i < c.size(); i++) {
        ketQua += c[i] * (long long) i - tongTruoc;
        tongTruoc += c[i];
    }

    return ketQua;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> loai(n);
    vector<long long> tatCa(n);
    vector<vector<long long>> theoLoai(m + 1);

    for (int &b : loai) cin >> b;

    for (int i = 0; i < n; i++) {
        cin >> tatCa[i];
        theoLoai[loai[i]].push_back(tatCa[i]);
    }

    long long dapAn = tongChenhLech(tatCa);

    for (auto &nhom : theoLoai) {
        dapAn -= tongChenhLech(nhom);
    }

    cout << dapAn << '\n';

    return 0;
}
