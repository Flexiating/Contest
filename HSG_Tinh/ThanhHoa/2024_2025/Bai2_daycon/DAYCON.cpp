// Dãy con - sắp xếp theo giá trị, O(n log n)
//
// Điều kiện thứ ba buộc mỗi dãy con gồm các số liền nhau khi sắp A theo giá trị. Dãy con lại
// phải tăng theo thứ tự ban đầu, nên vị trí của các số đó cũng phải tăng dần.
//
// Duyệt các số từ nhỏ tới lớn: chỉ phải mở dãy con mới khi số tiếp theo đứng trước số vừa xét.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> so(n);    // (giá trị, vị trí)

    for (int i = 0; i < n; i++) {
        cin >> so[i].first;
        so[i].second = i;
    }

    sort(so.begin(), so.end());

    int dapAn = 1;

    for (int i = 1; i < n; i++) {
        if (so[i].second < so[i - 1].second) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
