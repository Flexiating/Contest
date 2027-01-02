// Kế hoạch sản xuất - quy hoạch động theo từng bit
//
// Viết các x_k ở hệ nhị phân và chọn bit của chúng từ thấp lên cao. Ở bit thứ t,
// nếu chọn tập sản phẩm S có bit bằng 1 thì tổng của P tăng thêm
//     (tổng a_k với k thuộc S) * 2^t.
//
// Như phép cộng có nhớ, chỉ cần biết phần nhớ (nhoP, nhoQ) chuyển sang bit sau.
// Tổng các a_k không quá 50 nên phần nhớ cũng không quá 50.

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;
const int SO_BIT = 30;
const int NHO = 50;              // phần nhớ lớn nhất
const int TONG = 2 * NHO;        // phần nhớ cộng với tổng ở bit đang xét

int main() {
    int m, A, B;
    cin >> m >> A >> B;

    vector<int> a(m), b(m);
    for (int k = 0; k < m; k++) cin >> a[k] >> b[k];

    using Bang = vector<vector<int>>;

    Bang f(NHO + 1, vector<int>(NHO + 1, 0));
    f[0][0] = 1;

    for (int t = 0; t < SO_BIT; t++) {
        // g[p][q]: số cách để ở bit t, tổng kể cả phần nhớ là p và q.
        Bang g(TONG + 1, vector<int>(TONG + 1, 0));

        for (int p = 0; p <= NHO; p++) {
            for (int q = 0; q <= NHO; q++) g[p][q] = f[p][q];
        }

        // Mỗi sản phẩm có bit t bằng 0 hoặc 1: giống cái túi, mỗi vật chọn tối đa một lần.
        for (int k = 0; k < m; k++) {
            for (int p = TONG; p >= a[k]; p--) {
                for (int q = TONG; q >= b[k]; q--) {
                    g[p][q] = (g[p][q] + g[p - a[k]][q - b[k]]) % MOD;
                }
            }
        }

        int bitA = (A >> t) & 1;
        int bitB = (B >> t) & 1;

        // Bit cuối của tổng phải đúng bằng bit của A và B; phần còn lại nhớ sang bit sau.
        for (int p = 0; p <= NHO; p++) {
            for (int q = 0; q <= NHO; q++) {
                int tongP = 2 * p + bitA, tongQ = 2 * q + bitB;
                f[p][q] = (tongP <= TONG && tongQ <= TONG ? g[tongP][tongQ] : 0);
            }
        }
    }

    cout << f[0][0] << endl;

    return 0;
}
