// Trạm trung chuyển - quy hoạch động với tối ưu Knuth, O(N^2)
//
// Chi phí của một nhóm [l, r] nhỏ nhất khi trạm đặt ở trung vị có trọng số: vị trí p đầu tiên mà tổng a từ l tới p đạt ít
// nhất một nửa tổng cả nhóm. Cố định l và tăng r thì p chỉ đi sang phải, nên tính được mọi chi phí trong O(N^2) nhờ tổng
// tiền tố của a_i và i * a_i.
//
// Gọi f[k][i] là chi phí nhỏ nhất khi chia i cảm biến đầu thành k nhóm, và vt[k][i] là chỗ cắt cuối cùng tốt nhất. Hàm chi
// phí thỏa bất đẳng thức tứ giác, nên vt[k - 1][i] <= vt[k][i] <= vt[k][i + 1]. Chỉ thử các chỗ cắt trong khoảng đó thì
// tổng số phép thử là O(N^2).

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 4e18;

int n, k;
vector<long long> tongA, tongIA;
vector<vector<long long>> chiPhi;

// Tổng a_i * |i - p| với i từ l tới r.
long long tinh(int l, int r, int p) {
    long long trai = p * (tongA[p] - tongA[l - 1]) - (tongIA[p] - tongIA[l - 1]);
    long long phai = (tongIA[r] - tongIA[p]) - p * (tongA[r] - tongA[p]);

    return trai + phai;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;

    tongA.assign(n + 1, 0);
    tongIA.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;

        tongA[i] = tongA[i - 1] + a;
        tongIA[i] = tongIA[i - 1] + a * i;
    }

    chiPhi.assign(n + 1, vector<long long>(n + 1, 0));
    for (int l = 1; l <= n; l++) {
        int p = l;

        for (int r = l; r <= n; r++) {
            while (2 * (tongA[p] - tongA[l - 1]) < tongA[r] - tongA[l - 1]) p++;
            chiPhi[l][r] = tinh(l, r, p);
        }
    }

    vector<long long> truoc(n + 1, VO_CUNG), nay(n + 1);
    vector<int> vt(n + 2, 0);
    truoc[0] = 0;

    for (int nhom = 1; nhom <= k; nhom++) {
        fill(nay.begin(), nay.end(), VO_CUNG);
        vt[n + 1] = n;

        for (int i = n; i >= nhom; i--) {
            int tu = max(vt[i], nhom - 1), den = min(vt[i + 1], i - 1);

            for (int cat = tu; cat <= den; cat++) {
                long long x = truoc[cat] + chiPhi[cat + 1][i];

                if (x < nay[i]) {
                    nay[i] = x;
                    vt[i] = cat;
                }
            }
        }

        swap(truoc, nay);
    }

    cout << truoc[n] << '\n';

    return 0;
}
