// Fibonacci - O(N * 72 * log N)
//
// cach[i] là số cách chia i phần tử đầu. Đoạn cuối có tổng là một số Fibonacci
// F, nên cach[i] là tổng cach[j] trên mọi j < i có tong[i] - tong[j] = F.
//
// Vì A_i có thể bằng 0 nên nhiều j có cùng tổng dồn. Nhóm các j theo giá trị
// tổng: nhom[s] là tổng cach[j] của các j đã qua có tong[j] = s. Tổng dồn không
// giảm nên các giá trị khác nhau đã được sắp sẵn; với mỗi số Fibonacci dùng
// một con trỏ chỉ tăng.

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> fibo = {0, 1, 2};   // các giá trị khác nhau

    while (fibo.back() < 100'000'000'000'000LL) {
        fibo.push_back(fibo[fibo.size() - 1] + fibo[fibo.size() - 2]);
    }

    vector<long long> giaTri = {0};   // các tổng dồn khác nhau, tăng dần
    vector<long long> nhom = {1};     // tổng số cách ứng với từng giá trị
    vector<int> conTro(fibo.size(), 0);

    long long tong = 0, cach = 1;

    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;

        tong += a;
        cach = 0;

        for (size_t t = 0; t < fibo.size() && fibo[t] <= tong; t++) {
            long long can = tong - fibo[t];
            int &p = conTro[t];

            while (p < (int) giaTri.size() && giaTri[p] < can) p++;

            if (p < (int) giaTri.size() && giaTri[p] == can) cach += nhom[p];
        }

        cach %= MOD;

        if (giaTri.back() == tong) {
            nhom.back() = (nhom.back() + cach) % MOD;
        } else {
            giaTri.push_back(tong);
            nhom.push_back(cach);
        }
    }

    cout << cach << '\n';

    return 0;
}
