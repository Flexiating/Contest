// Chọn không kề nhau - O(N * tổng giá trị)
//
// Ngân sách lớn nhưng tổng giá trị chỉ tới 250 * 100 = 25 000, nên quy hoạch
// động theo giá trị. Gọi f[i][t] là chi phí ít nhất để đạt đúng tổng giá trị t
// khi chỉ dùng i vật đầu:
//     f[i][t] = min(f[i - 1][t], f[i - 2][t - v_i] + c_i).
// Chi phí vượt B thì coi như không được, nhờ vậy không bị tràn số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long b;
    cin >> n >> b;

    const long long KHONG_DUOC = LLONG_MAX;
    const int MAX_GIA_TRI = (n + 1) / 2 * 100;

    vector<long long> truocNua(MAX_GIA_TRI + 1, KHONG_DUOC);   // f[i - 2]
    truocNua[0] = 0;

    vector<long long> truoc = truocNua;                        // f[i - 1]

    for (int i = 1; i <= n; i++) {
        long long c;
        int v;
        cin >> c >> v;

        vector<long long> nay = truoc;

        for (int t = v; t <= MAX_GIA_TRI; t++) {
            long long cu = truocNua[t - v];

            if (cu != KHONG_DUOC && c <= b - cu) nay[t] = min(nay[t], cu + c);
        }

        truocNua = truoc;
        truoc = nay;
    }

    int dapAn = 0;

    for (int t = 0; t <= MAX_GIA_TRI; t++) {
        if (truoc[t] != KHONG_DUOC) dapAn = t;
    }

    cout << dapAn << '\n';

    return 0;
}
