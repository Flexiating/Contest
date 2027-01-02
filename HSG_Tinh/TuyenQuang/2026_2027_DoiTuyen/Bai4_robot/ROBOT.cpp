// Rô bốt - quy hoạch động với ngăn xếp đơn điệu, O(n * k); riêng dãy không giảm tính trong O(n)
//
// Gọi f[c][i] là tổng nhỏ nhất khi chia i quả đầu thành c lô: f[c][i] = min f[c - 1][j] + max(a[j + 1..i]) với j < i.
//
// Khi i tăng, các vị trí j có cùng giá trị max(a[j + 1..i]) tạo thành từng nhóm liên tiếp, và các giá trị này giảm dần. Giữ các nhóm
// trong ngăn xếp: mỗi nhóm nhớ giá trị lớn nhất, f[c - 1][j] nhỏ nhất trong nhóm và kết quả tốt nhất tính từ đáy ngăn xếp tới nhóm.
// Thêm a[i] thì gộp các nhóm có giá trị không quá a[i].
//
// Với dãy không giảm, mỗi lô tốn đúng phần tử cuối của lô. Lô cuối luôn tốn a[n], các lô còn lại nên là k - 1 quả đầu tiên, mỗi quả
// một lô.

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 4e18;

struct Nhom {
    int lonNhat;
    long long fNhoNhat, totNhat;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    if (is_sorted(a.begin() + 1, a.end())) {
        long long tong = a[n];
        for (int i = 1; i < k; i++) tong += a[i];
        cout << tong << '\n';
        return 0;
    }

    vector<long long> truoc(n + 1, VO_CUNG), nay(n + 1);
    vector<Nhom> nganXep(n + 1);
    truoc[0] = 0;

    for (int lo = 1; lo <= k; lo++) {
        int dinh = 0;   // nganXep[0] là phần tử cầm canh
        nganXep[0] = {INT_MAX, VO_CUNG, VO_CUNG};
        fill(nay.begin(), nay.end(), VO_CUNG);

        for (int i = lo; i <= n; i++) {
            long long f = truoc[i - 1];
            while (nganXep[dinh].lonNhat <= a[i]) {
                f = min(f, nganXep[dinh].fNhoNhat);
                dinh--;
            }

            Nhom moi = {a[i], f, min(nganXep[dinh].totNhat, f + a[i])};
            nganXep[++dinh] = moi;
            nay[i] = moi.totNhat;
        }

        swap(truoc, nay);
    }

    cout << truoc[n] << '\n';

    return 0;
}
