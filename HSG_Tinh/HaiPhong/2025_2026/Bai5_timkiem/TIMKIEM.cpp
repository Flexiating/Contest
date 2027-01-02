// Tìm kiếm - sàng trên đoạn và ngăn xếp đơn điệu
//
// Các số nằm trong một đoạn dài không quá 10^6 + 1, nên dùng sàng để đếm ước của mọi số
// trong đoạn.
//
// Duyệt dãy từ phải sang trái. Ngăn xếp giữ các vị trí có số ước giảm dần từ đáy lên đỉnh.
// Bỏ các vị trí ở đỉnh có số ước không lớn hơn số đang xét, đỉnh còn lại là kết quả.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    int nho = *min_element(a.begin(), a.end());
    int lon = *max_element(a.begin(), a.end());

    vector<int> conLai(lon - nho + 1), soUoc(lon - nho + 1, 1);
    iota(conLai.begin(), conLai.end(), nho);

    int can = sqrt((double)lon) + 1;
    vector<bool> hopSo(can + 1, false);

    for (int p = 2; p <= can; p++) {
        if (hopSo[p]) continue;

        for (long long x = 1LL * p * p; x <= can; x += p) hopSo[x] = true;

        for (long long x = (nho + p - 1LL) / p * p; x <= lon; x += p) {
            int i = x - nho, mu = 0;

            while (conLai[i] % p == 0) {
                conLai[i] /= p;
                mu++;
            }

            soUoc[i] *= mu + 1;
        }
    }

    vector<int> f(n), dapAn(n), nganXep;

    for (int i = 0; i < n; i++) {
        int j = a[i] - nho;
        f[i] = soUoc[j] * (conLai[j] > 1 ? 2 : 1);
    }

    for (int i = n - 1; i >= 0; i--) {
        while (!nganXep.empty() && f[nganXep.back()] <= f[i]) nganXep.pop_back();

        dapAn[i] = nganXep.empty() ? -1 : a[nganXep.back()];
        nganXep.push_back(i);
    }

    for (int i = 0; i < n; i++) cout << dapAn[i] << " \n"[i == n - 1];

    return 0;
}
