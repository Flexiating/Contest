// Tổ hợp tên lửa - tìm kiếm nhị phân và bitset, O(NP log N / 64)
//
// Tên lửa i là thiết yếu khi có một tổ hợp của các tên lửa khác có tổng nằm trong đoạn [P - a_i, P - 1].
//
// Nhận xét: nếu i thiết yếu và a_j >= a_i thì j cũng thiết yếu. Xét tổ hợp S chứng tỏ i thiết yếu: nếu S không có j
// thì thay i bằng j, nếu S đã có j thì giữ nguyên S.
//
// Vậy sau khi sắp tăng dần, các tên lửa thiết yếu là một đoạn cuối. Tìm kiếm nhị phân tên lửa nhỏ nhất, mỗi lần kiểm
// tra bằng bài toán cái túi với bitset.

#include <bits/stdc++.h>
using namespace std;

const int MAXP = 5001;

int n, P;
vector<pair<int, int>> tenLua;    // (sức công phá, số hiệu), sắp tăng dần

bool thietYeu(int i) {
    bitset<MAXP> tong;
    tong[0] = 1;

    for (int j = 0; j < n; j++) {
        if (j != i && tenLua[j].first < P) tong |= tong << tenLua[j].first;
    }

    for (int s = max(0, P - tenLua[i].first); s < P; s++) {
        if (tong[s]) return true;
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> P;

    tenLua.resize(n);

    for (int i = 0; i < n; i++) {
        cin >> tenLua[i].first;
        tenLua[i].second = i + 1;
    }

    sort(tenLua.begin(), tenLua.end());

    int thap = 0;
    int cao = n;

    while (thap < cao) {
        int giua = (thap + cao) / 2;

        if (thietYeu(giua)) {
            cao = giua;
        } else {
            thap = giua + 1;
        }
    }

    vector<int> dapAn;
    for (int i = thap; i < n; i++) dapAn.push_back(tenLua[i].second);

    sort(dapAn.begin(), dapAn.end());

    for (int x : dapAn) cout << x << ' ';
    cout << endl;

    return 0;
}
