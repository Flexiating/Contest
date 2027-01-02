// Số đẹp - sinh số đối xứng
//
// Số đối xứng ít hơn số nguyên tố rất nhiều: từ 1 tới 10^9 chỉ có khoảng
// 110 000 số. Vì thế sinh mọi số đối xứng từ nửa đầu của nó, rồi mới kiểm tra
// nguyên tố. Để kiểm tra nhanh, chỉ chia thử cho các số nguyên tố tới căn
// bậc hai của 10^9.

#include <bits/stdc++.h>
using namespace std;

const int CAN = 31700;

vector<int> nguyenToNho;

bool nguyenTo(long long x) {
    if (x < 2) return false;

    for (int p : nguyenToNho) {
        if ((long long) p * p > x) break;
        if (x % p == 0) return false;
    }

    return true;
}

int main() {
    vector<bool> hopSo(CAN + 1, false);

    for (int i = 2; i <= CAN; i++) {
        if (hopSo[i]) continue;

        nguyenToNho.push_back(i);
        for (int j = 2 * i; j <= CAN; j += i) hopSo[j] = true;
    }

    long long a, b;
    cin >> a >> b;

    int dem = 0;

    for (int nua = 1; nua <= 99999; nua++) {
        string dau = to_string(nua);
        string cuoi(dau.rbegin(), dau.rend());

        // Độ dài chẵn: abc -> abccba. Độ dài lẻ: abc -> abcba.
        for (string s : {dau + cuoi, dau + cuoi.substr(1)}) {
            long long x = stoll(s);

            if (a <= x && x <= b && nguyenTo(x)) dem++;
        }
    }

    cout << dem << '\n';

    return 0;
}
