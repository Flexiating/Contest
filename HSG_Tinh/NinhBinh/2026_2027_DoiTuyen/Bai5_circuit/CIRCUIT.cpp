// Mạch nửa đường tròn - dãy con tăng và giảm dài nhất, O(n log n)
//
// Điểm 0 nằm ngoài cùng bên trái. Sau khi vẽ nửa đường tròn từ điểm p tới điểm q, mọi điểm sau đó phải nằm hết về một phía của q,
// nếu không thì sẽ có một nửa đường tròn cắt qua nửa đường tròn vừa vẽ. Ngược lại, nếu mọi điểm đều có tính chất này thì không có
// giao cắt. Một điểm được dời đi luôn có thể đặt sát điểm giữ nguyên đứng ngay sau nó, nên không gây thêm giao cắt.
//
// Vậy cần giữ lại dãy con dài nhất mà mỗi phần tử hoặc nhỏ hơn, hoặc lớn hơn mọi phần tử đứng sau. Nếu phần tử cuối của dãy con là
// x_i thì dãy con gồm một dãy tăng và một dãy giảm cùng kết thúc ở x_i. Hai dãy này không chung phần tử nào khác.

#include <bits/stdc++.h>
using namespace std;

// Độ dài dãy con tăng nghiêm ngặt dài nhất kết thúc ở từng vị trí.
vector<int> dayTang(const vector<int> &x) {
    vector<int> cuoi, doDai;
    for (int v : x) {
        int p = lower_bound(cuoi.begin(), cuoi.end(), v) - cuoi.begin();
        if (p == (int)cuoi.size()) cuoi.push_back(v);
        else cuoi[p] = v;
        doDai.push_back(p + 1);
    }
    return doDai;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> x(n), doi(n);
    for (int i = 0; i < n; i++) {
        cin >> x[i];
        doi[i] = -x[i];
    }

    vector<int> tang = dayTang(x), giam = dayTang(doi);

    int giuLai = 0;
    for (int i = 0; i < n; i++) giuLai = max(giuLai, tang[i] + giam[i] - 1);

    cout << n - giuLai << '\n';

    return 0;
}
