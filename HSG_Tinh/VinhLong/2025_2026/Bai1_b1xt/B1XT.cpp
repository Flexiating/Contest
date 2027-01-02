// Xếp thẻ - O(N log N * L)
//
// Thẻ x nên đứng trước thẻ y khi ghép x + y cho số lớn hơn y + x. Hai xâu ghép
// có cùng độ dài nên so sánh theo thứ tự từ điển là so sánh giá trị. Quan hệ
// này có tính bắc cầu nên dùng được để sắp xếp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> the(n);
    for (auto &x : the) cin >> x;

    sort(the.begin(), the.end(), [](const string &x, const string &y) {
        return x + y > y + x;
    });

    for (auto &x : the) cout << x;
    cout << '\n';

    return 0;
}
