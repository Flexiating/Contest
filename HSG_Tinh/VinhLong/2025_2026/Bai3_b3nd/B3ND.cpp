// Nhận diện - O(N)
//
// Duyệt từ trái sang phải, ngăn xếp giữ các robot còn có thể được nhận diện
// về sau, chiều cao không tăng từ đáy lên đỉnh. Robot cùng chiều cao gộp thành
// một nhóm kèm số lượng.
//
// Robot mới cao h:
//   - nhận diện mọi robot thấp hơn h trên ngăn xếp, rồi các robot đó bị che;
//   - nhận diện mọi robot cao bằng h;
//   - nhận diện thêm một robot cao hơn h gần nhất, nếu có.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> nganXep;   // (chiều cao, số robot)
    long long dapAn = 0;

    while (n--) {
        int h;
        cin >> h;

        while (!nganXep.empty() && nganXep.back().first < h) {
            dapAn += nganXep.back().second;
            nganXep.pop_back();
        }

        int cungCao = 0;

        if (!nganXep.empty() && nganXep.back().first == h) {
            cungCao = nganXep.back().second;
            dapAn += cungCao;
            nganXep.pop_back();
        }

        if (!nganXep.empty()) dapAn++;

        nganXep.push_back({h, cungCao + 1});
    }

    cout << dapAn << '\n';

    return 0;
}
