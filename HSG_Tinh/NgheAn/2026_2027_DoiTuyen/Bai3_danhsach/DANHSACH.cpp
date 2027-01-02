// Danh sách - tham lam từ trái sang phải, O(n log n)
//
// Vị trí được chọn có thể giữ nguyên giá trị, nên "đúng k vị trí" cũng như "không quá k".
//
// Đi từ trái sang phải, giữ:
//   - conLai: số vị trí còn được chọn thêm;
//   - dangCam: các giá trị đã lấy ra khỏi chỗ cũ mà chưa đặt lại;
//   - đã đặt trước một số vị trí phía sau (giá trị của chúng đã được mang lên phía trước).
//
// Ở vị trí i có giá trị x:
//   - Nếu i đã bị đặt trước thì bắt buộc phải đặt một giá trị vào đây: giá trị nhỏ nhất đang
//     cầm, hoặc mang một giá trị nhỏ hơn nữa từ phía sau lên (tốn 1 lượt chọn).
//   - Nếu chưa, có thể thay x bằng giá trị đang cầm (tốn 1 lượt: vị trí i) hoặc bằng giá trị
//     phía sau (tốn 2 lượt: vị trí i và vị trí phía sau). Chỉ thay khi nhỏ hơn x.
//
// Khi nhiều vị trí phía sau có cùng giá trị nhỏ nhất, lấy vị trí xa nhất vì giá trị lớn hơn sẽ
// bị đẩy vào đó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, conLai;
    cin >> n >> conLai;

    vector<int> x(n);
    set<pair<int, int>> phiaSau;    // (giá trị, -vị trí) của các vị trí phía sau chưa đặt trước

    for (int i = 0; i < n; i++) {
        cin >> x[i];
        phiaSau.insert({x[i], -i});
    }

    priority_queue<int, vector<int>, greater<int>> dangCam;
    vector<bool> datTruoc(n, false);

    const int VO_CUNG = INT_MAX;

    auto mangLen = [&]() {
        auto [giaTri, am] = *phiaSau.begin();
        phiaSau.erase(phiaSau.begin());
        datTruoc[-am] = true;
        conLai--;

        return giaTri;
    };

    for (int i = 0; i < n; i++) {
        phiaSau.erase({x[i], -i});

        int cam = dangCam.empty() ? VO_CUNG : dangCam.top();
        int sau = phiaSau.empty() ? VO_CUNG : phiaSau.begin()->first;

        if (datTruoc[i]) {
            if (sau < cam && conLai >= 1) {
                x[i] = mangLen();
            } else {
                x[i] = cam;
                dangCam.pop();
            }

            continue;
        }

        if (sau < cam && sau < x[i] && conLai >= 2) {
            conLai--;
            dangCam.push(x[i]);
            x[i] = mangLen();
        } else if (cam < x[i] && conLai >= 1) {
            conLai--;
            dangCam.pop();
            dangCam.push(x[i]);
            x[i] = cam;
        }
    }

    for (int i = 0; i < n; i++) cout << x[i] << " \n"[i == n - 1];

    return 0;
}
