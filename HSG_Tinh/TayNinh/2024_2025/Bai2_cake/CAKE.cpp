// Bánh Trung thu - quy hoạch động với hàng đợi đơn điệu, O(N * K)
//
// f[i][p]: điểm lớn nhất khi đã chọn i chiếc và chiếc thứ i ở vị trí p:
//     f[i][p] = i * A[p] + max(f[i - 1][t]) với p - M <= t <= p - 1.
//
// Khi p tăng dần, các t cần xét tạo thành một cửa sổ trượt dài M, nên số lớn nhất
// được giữ bằng một hàng đợi có giá trị giảm dần.

#include <bits/stdc++.h>
using namespace std;

const long long KHONG_THE = LLONG_MIN / 2;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    vector<long long> truoc = a;    // ứng với i = 1: chiếc đầu tiên ở đâu cũng được
    vector<long long> moi(n);
    vector<int> hangDoi(n);

    for (int i = 2; i <= k; i++) {
        int dau = 0, cuoi = 0;      // hàng đợi nằm trong [dau, cuoi)

        for (int p = 0; p < n; p++) {
            if (dau < cuoi && hangDoi[dau] < p - m) dau++;

            long long totNhat = (dau < cuoi ? truoc[hangDoi[dau]] : KHONG_THE);
            moi[p] = (totNhat == KHONG_THE ? KHONG_THE : totNhat + i * a[p]);

            // Đưa p vào để dùng cho các vị trí sau.
            if (truoc[p] == KHONG_THE) continue;

            while (dau < cuoi && truoc[hangDoi[cuoi - 1]] <= truoc[p]) cuoi--;
            hangDoi[cuoi++] = p;
        }

        swap(truoc, moi);
    }

    cout << *max_element(truoc.begin(), truoc.end()) << endl;

    return 0;
}
