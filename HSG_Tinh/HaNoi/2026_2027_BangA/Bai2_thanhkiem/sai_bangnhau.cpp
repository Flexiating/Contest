// SAI: bỏ quên trường hợp hai thanh kiếm có sức tấn công bằng nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<pair<int, int>> kiem(n);
    for (auto &[a, b] : kiem) cin >> a >> b;

    // Lẽ ra khi a bằng nhau phải xét b lớn trước.
    sort(kiem.begin(), kiem.end(), [](auto x, auto y) {
        return x.first != y.first ? x.first > y.first : x.second < y.second;
    });

    int dem = 0, lonNhat = 0;

    for (auto [a, b] : kiem) {
        if (b > lonNhat) {
            dem++;
            lonNhat = b;
        }
    }

    cout << dem << '\n';
}
