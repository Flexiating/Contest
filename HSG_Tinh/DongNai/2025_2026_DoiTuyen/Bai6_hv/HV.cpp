// Hai hình vuông - O(n log n) cho mỗi bộ dữ liệu
//
// q = 1. Xét hình chữ nhật nhỏ nhất chứa mọi điểm. Có thể dời hai hình vuông vào hai góc
// đối nhau của nó mà vẫn phủ hết các điểm. Với mỗi điểm và mỗi cách chọn cặp góc, tính
// cạnh cần thiết nếu dùng góc gần hơn; kết quả là số lớn nhất trong các số đó.
//
// q = 2. Hai hình vuông không có điểm chung thì tách được bằng một đường thẳng đứng hoặc
// nằm ngang. Sắp điểm theo x (rồi theo y), chia thành phần đầu và phần sau tại chỗ hai
// toạ độ khác nhau; cạnh cần thiết là chiều lớn nhất của hai hình chữ nhật bao.

#include <bits/stdc++.h>
using namespace std;

using Diem = array<long long, 2>;

struct Bao {
    long long nho[2] = {LLONG_MAX, LLONG_MAX};
    long long lon[2] = {LLONG_MIN, LLONG_MIN};

    void them(const Diem &p) {
        for (int t = 0; t < 2; t++) {
            nho[t] = min(nho[t], p[t]);
            lon[t] = max(lon[t], p[t]);
        }
    }

    // Cạnh của hình vuông nhỏ nhất chứa mọi điểm đã thêm.
    long long canh() const {
        return max(lon[0] - nho[0], lon[1] - nho[1]);
    }
};

long long duocGiaoNhau(const vector<Diem> &diem, const Bao &bao) {
    long long cheoXuoi = 0, cheoNguoc = 0;

    for (auto [x, y] : diem) {
        long long trai = x - bao.nho[0], phai = bao.lon[0] - x;
        long long duoi = y - bao.nho[1], tren = bao.lon[1] - y;

        cheoXuoi = max(cheoXuoi, min(max(trai, duoi), max(phai, tren)));
        cheoNguoc = max(cheoNguoc, min(max(trai, tren), max(phai, duoi)));
    }

    return min(cheoXuoi, cheoNguoc);
}

long long tachRoi(vector<Diem> diem, const Bao &bao) {
    int n = diem.size();
    long long totNhat = bao.canh();    // một hình vuông phủ hết, hình kia để ở xa

    for (int truc = 0; truc < 2; truc++) {
        sort(diem.begin(), diem.end(), [&](const Diem &a, const Diem &b) { return a[truc] < b[truc]; });

        vector<long long> canhSau(n);    // cạnh cần cho các điểm i..n-1
        Bao sau;

        for (int i = n - 1; i >= 0; i--) {
            sau.them(diem[i]);
            canhSau[i] = sau.canh();
        }

        Bao dau;

        for (int i = 0; i + 1 < n; i++) {
            dau.them(diem[i]);

            if (diem[i][truc] < diem[i + 1][truc]) {
                totNhat = min(totNhat, max(dau.canh(), canhSau[i + 1]));
            }
        }
    }

    return totNhat;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int soBo, q;
    cin >> soBo >> q;

    while (soBo--) {
        int n;
        cin >> n;

        vector<Diem> diem(n);
        Bao bao;

        for (Diem &p : diem) {
            cin >> p[0] >> p[1];
            bao.them(p);
        }

        cout << (q == 1 ? duocGiaoNhau(diem, bao) : tachRoi(diem, bao)) << '\n';
    }

    return 0;
}
