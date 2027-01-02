// FARM - O(N * B + (S / B) * N log S), với S là tổng trị tuyệt đối, B là ngưỡng chia
//
// Gọi P[i] là tổng i số đầu. Các đoạn có tổng dương, không giảm, cộng lại không quá
// S, nên số đoạn có tổng lớn hơn B không quá S / B. Các đoạn đó đứng cuối dãy.
//
// Phần đầu, các đoạn có tổng không quá B: xét tổng v = 1, 2, ..., B theo thứ tự.
// nhieu[i] là số đoạn nhiều nhất khi chia i số đầu thành các đoạn có tổng không quá
// v. Thêm một đoạn có tổng đúng v kết thúc ở i: cần j < i với P[j] = P[i] - v.
//
// Phần cuối, các đoạn có tổng lớn hơn B: xét số đoạn t = 1, 2, ... dauLon[i] là
// tổng lớn nhất của đoạn đầu tiên khi chia các số sau vị trí i thành t đoạn. Đoạn
// đầu kết thúc ở j > i phải có P[j] - P[i] <= dauLon[j] của t - 1, tức là
// P[j] - dauLon[j] <= P[i]; cần P[j] lớn nhất nên dùng cây Fenwick lấy max.

#include <bits/stdc++.h>
using namespace std;

const int B = 700;
const int KHONG_CO = -1'000'000'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> P(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> P[i];
        P[i] += P[i - 1];
    }

    // Dời các tổng cho không âm.
    int nhoNhat = *min_element(P.begin(), P.end());
    for (int &x : P) x -= nhoNhat;

    int lonNhat = *max_element(P.begin(), P.end());

    // Phần đầu.
    vector<int> nhieu(n + 1, KHONG_CO);
    vector<int> totNhat(lonNhat + 1, KHONG_CO);   // theo giá trị P, trong các j đã qua
    nhieu[0] = 0;

    for (int v = 1; v <= B; v++) {
        for (int i = 0; i <= n; i++) {
            if (P[i] >= v) nhieu[i] = max(nhieu[i], totNhat[P[i] - v] + 1);

            totNhat[P[i]] = max(totNhat[P[i]], nhieu[i]);
        }

        for (int i = 0; i <= n; i++) totNhat[P[i]] = KHONG_CO;
    }

    // Phần cuối.
    int dapAn = nhieu[n];
    vector<int> dauLon(n + 1, KHONG_CO);
    dauLon[n] = lonNhat + 1;   // chưa có đoạn nào thì không bị chặn

    vector<int> cay(lonNhat + 2);

    for (int t = 1; ; t++) {
        vector<int> moi(n + 1, KHONG_CO);
        bool coCach = false;

        fill(cay.begin(), cay.end(), KHONG_CO);

        for (int i = n; i >= 0; i--) {
            int xa = KHONG_CO;   // P[j] lớn nhất thoả mãn
            for (int k = P[i] + 1; k > 0; k -= k & -k) xa = max(xa, cay[k]);

            if (xa - P[i] > B) {
                moi[i] = xa - P[i];
                coCach = true;
                dapAn = max(dapAn, nhieu[i] + t);
            }

            if (dauLon[i] != KHONG_CO) {
                int khoa = max(0, P[i] - dauLon[i]);
                for (int k = khoa + 1; k <= lonNhat + 1; k += k & -k) cay[k] = max(cay[k], P[i]);
            }
        }

        if (!coCach) break;
        dauLon = moi;
    }

    cout << dapAn << '\n';

    return 0;
}
