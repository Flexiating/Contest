// Mạng máy tính - rừng khung lớn nhất, O(m log m)
//
// Nếu mạng có C thành phần liên thông thì cần ít nhất C - 1 lần nối lại dây.
//
// Chuyển một dây là cầu thì số thành phần không giảm: bỏ dây ra làm tăng một, cắm lại chỉ giảm được một. Ngược
// lại, một dây nằm trên chu trình chỉ cần rút một đầu, chi phí c, là nối được thêm một thành phần.
//
// Vậy cần chọn C - 1 dây rẻ nhất sao cho bỏ chúng đi không làm thay đổi tính liên thông. Ta giữ lại rừng khung
// có tổng chi phí lớn nhất; các dây ngoài rừng khung đều bỏ được, lấy C - 1 dây rẻ nhất trong đó.
// Vì m >= n - 1 nên luôn có đủ dây.

#include <bits/stdc++.h>
using namespace std;

vector<int> goc;

int timGoc(int x) {
    while (goc[x] != x) {
        goc[x] = goc[goc[x]];
        x = goc[x];
    }

    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int, 3>> day(m);    // (chi phí, u, v)
    for (auto &[c, u, v] : day) cin >> u >> v >> c;

    sort(day.rbegin(), day.rend());

    goc.resize(n + 1);
    iota(goc.begin(), goc.end(), 0);

    int soThanhPhan = n;
    vector<int> dayThua;    // chi phí các dây ngoài rừng khung, giảm dần

    for (auto [c, u, v] : day) {
        int x = timGoc(u);
        int y = timGoc(v);

        if (x == y) {
            dayThua.push_back(c);
        } else {
            goc[x] = y;
            soThanhPhan--;
        }
    }

    long long dapAn = 0;

    for (int i = 0; i < soThanhPhan - 1; i++) {
        dapAn += dayThua.back();
        dayThua.pop_back();
    }

    cout << dapAn << endl;

    return 0;
}
