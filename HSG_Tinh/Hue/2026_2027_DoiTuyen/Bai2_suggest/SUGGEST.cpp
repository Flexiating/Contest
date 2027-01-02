// Gợi ý lệnh - cây tiền tố, O(tổng độ dài)
//
// Mỗi nút của cây ứng với một tiền tố, và nhớ lệnh tốt nhất trong các lệnh có tiền tố đó. Khi
// thêm một lệnh, đi dọc theo lệnh và cập nhật từng nút. Khi hỏi, đi dọc theo p rồi đọc kết quả.
//
// Chỉ so sánh hai lệnh theo thứ tự từ điển khi chúng có cùng độ phổ biến.

#include <bits/stdc++.h>
using namespace std;

struct Nut {
    int con[26];
    int totNhat;    // số hiệu của lệnh tốt nhất, -1 nếu chưa có
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    vector<Nut> cay;
    vector<string> lenh;
    vector<int> phoBien;

    auto taoNut = [&]() {
        Nut moi;
        fill(moi.con, moi.con + 26, 0);
        moi.totNhat = -1;
        cay.push_back(moi);

        return (int)cay.size() - 1;
    };

    auto totHon = [&](int a, int b) {
        if (b == -1) return true;
        if (phoBien[a] != phoBien[b]) return phoBien[a] > phoBien[b];
        return lenh[a] < lenh[b];
    };

    taoNut();

    while (q--) {
        int loai;
        string s;
        cin >> loai >> s;

        if (loai == 1) {
            int x;
            cin >> x;

            int id = lenh.size();
            lenh.push_back(s);
            phoBien.push_back(x);

            int nut = 0;

            for (char c : s) {
                if (cay[nut].con[c - 'a'] == 0) {
                    int moi = taoNut();
                    cay[nut].con[c - 'a'] = moi;
                }

                nut = cay[nut].con[c - 'a'];
                if (totHon(id, cay[nut].totNhat)) cay[nut].totNhat = id;
            }
        } else {
            int nut = 0;
            bool co = true;

            for (char c : s) {
                nut = cay[nut].con[c - 'a'];

                if (nut == 0) {
                    co = false;
                    break;
                }
            }

            cout << (co ? lenh[cay[nut].totNhat] : "-1") << '\n';
        }
    }

    return 0;
}
