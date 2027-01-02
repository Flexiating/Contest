// Số học - liệt kê các số nhiều ước, O(N log)
//
// Số nhỏ nhất có nhiều ước nhất luôn có dạng 2^e1 * 3^e2 * 5^e3 * ... với e1 >= e2 >= e3 >= ..., vì nếu
// không thì đổi chỗ các số mũ sẽ được một số nhỏ hơn mà vẫn có cùng số ước.
//
// Liệt kê mọi số dạng này không quá 10^18 (vài chục nghìn số), sắp tăng dần, chỉ giữ các số có nhiều ước hơn
// mọi số đứng trước. Với mỗi a_i, kết quả là số lớn nhất còn giữ mà không vượt quá a_i.

#include <bits/stdc++.h>
using namespace std;

const long long GIOI_HAN = 1000000000000000000LL;
const int NGUYEN_TO[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53};

vector<pair<long long, int>> ungVien;    // (số, số ước)

void lietKe(int viTri, int muToiDa, long long so, int soUoc) {
    ungVien.push_back({so, soUoc});
    if (viTri == 16) return;

    for (int mu = 1; mu <= muToiDa; mu++) {
        if (so > GIOI_HAN / NGUYEN_TO[viTri]) break;

        so *= NGUYEN_TO[viTri];
        lietKe(viTri + 1, mu, so, soUoc * (mu + 1));
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    lietKe(0, 60, 1, 1);
    sort(ungVien.begin(), ungVien.end());

    vector<pair<long long, int>> kiLuc;

    for (auto x : ungVien) {
        if (kiLuc.empty() || x.second > kiLuc.back().second) kiLuc.push_back(x);
    }

    int n;
    cin >> n;

    while (n--) {
        long long a;
        cin >> a;

        auto it = upper_bound(kiLuc.begin(), kiLuc.end(), make_pair(a, INT_MAX));
        it--;

        cout << it->first << ' ' << it->second << '\n';
    }

    return 0;
}
