// Hành trình - quy hoạch động với hàng đợi đơn điệu, O(N * căn(N))
//
// f[i] với số lớp áo ao: chi phí ít nhất khi vừa nghỉ ở trạm i và đang mặc ao lớp. Trạm nghỉ
// trước đó cách i không quá số lớp áo đang mặc, nên cần giá trị nhỏ nhất trên một cửa sổ.
//
// Số lớp áo không cần lớn. Giả sử lần mua cuối nâng từ ao lên ao + 1 và còn D km. Bỏ lần mua
// này thì bớt được ít nhất 1, còn số lần nghỉ tăng thêm từ 2 trở lên chỉ khi D > ao * (ao + 1).
// Vậy không bao giờ cần mua khi ao * (ao + 1) >= N, tức là chỉ cần khoảng căn(N) lớp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> c(n + 1, 0);
    for (int i = 1; i < n; i++) cin >> c[i];

    const long long VO_CUNG = LLONG_MAX / 4;

    vector<long long> f(n + 1, VO_CUNG);    // f của số lớp áo hiện tại, lúc đầu là phần mới mua
    f[0] = 0;

    long long dapAn = VO_CUNG;

    for (int ao = 1;; ao++) {
        vector<long long> muaThem(n + 1, VO_CUNG);
        deque<int> cuaSo;    // các trạm có f tăng dần, trạm đầu tốt nhất

        for (int i = 0; i <= n; i++) {
            if (!cuaSo.empty() && cuaSo.front() < i - ao) cuaSo.pop_front();

            long long den = cuaSo.empty() ? VO_CUNG : f[cuaSo.front()];

            if (i == n) {
                dapAn = min(dapAn, den);
                break;
            }

            f[i] = min(f[i], den + 1);
            muaThem[i] = den + 1 + c[i];

            while (!cuaSo.empty() && f[cuaSo.back()] >= f[i]) cuaSo.pop_back();
            cuaSo.push_back(i);
        }

        if (1LL * ao * (ao + 1) >= n) break;

        f = muaThem;
    }

    cout << dapAn << endl;

    return 0;
}
