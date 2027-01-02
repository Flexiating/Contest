// Các lớp tăng dần - tìm kiếm nhị phân trên số cuối của các lớp, O(N log N)
//
// Xét các số từ trái sang phải. Ở mỗi lượt quét, số x được giữ nếu nó lớn hơn số cuối của lớp, nếu không thì chuyển sang lượt
// sau. Vậy x thuộc lớp đầu tiên có số cuối nhỏ hơn x.
//
// Số cuối của các lớp luôn không tăng theo thứ tự lớp: x chỉ được đẩy qua các lớp có số cuối không nhỏ hơn x. Nhờ đó tìm được
// lớp của x bằng tìm kiếm nhị phân.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> lop;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        int thap = 0, cao = lop.size();
        while (thap < cao) {
            int giua = (thap + cao) / 2;

            if (lop[giua].back() < x) cao = giua;
            else thap = giua + 1;
        }

        if (thap == (int)lop.size()) lop.push_back({});
        lop[thap].push_back(x);
    }

    for (const vector<int> &l : lop) {
        for (size_t i = 0; i < l.size(); i++) cout << l[i] << " \n"[i + 1 == l.size()];
    }

    return 0;
}
