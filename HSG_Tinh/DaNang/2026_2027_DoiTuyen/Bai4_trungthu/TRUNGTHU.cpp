// Trung thu - tham lam với hàng đợi ưu tiên, O(n log n)
//
// Đèn i phải sơn xong trước thời điểm T - b_i. Đây là bài xếp việc có hạn chót.
//
// Xét các đèn theo hạn chót tăng dần, lần lượt nhận từng đèn. Nếu tổng thời gian sơn vượt
// hạn chót của đèn vừa nhận thì bỏ chiếc đèn sơn lâu nhất trong số đã nhận. Mỗi lần bỏ một
// chiếc nên số đèn giữ lại luôn nhiều nhất, và tổng thời gian sơn nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long T;
    cin >> n >> T;

    vector<pair<long long, long long>> den(n);    // (hạn chót, thời gian sơn)

    for (auto &[han, son] : den) {
        long long kho;
        cin >> son >> kho;
        han = T - kho;
    }

    sort(den.begin(), den.end());

    priority_queue<long long> daNhan;
    long long tongSon = 0;

    for (auto [han, son] : den) {
        daNhan.push(son);
        tongSon += son;

        if (tongSon > han) {
            tongSon -= daNhan.top();
            daNhan.pop();
        }
    }

    cout << daNhan.size() << endl;

    return 0;
}
