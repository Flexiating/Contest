// Chuỗi DNA - tự động Aho-Corasick và quy hoạch động, O(n * tổng độ dài mẫu)
//
// Khi viết dần xâu từ trái sang phải, chỉ cần nhớ hậu tố dài nhất đang trùng với
// phần đầu của một xâu cấm: đó là một nút trên cây tiền tố. Nút nào có hậu tố là
// một xâu cấm trọn vẹn thì không được tới.
//
// f[u] = số cách viết các kí tự đã xét để dừng ở nút u mà chưa chứa xâu cấm.

#include <bits/stdc++.h>
using namespace std;

const int MOD = 111'539'786;

struct Nut {
    int con[2] = {0, 0};
    int lienKet = 0;     // nút ứng với hậu tố dài nhất khác
    bool cam = false;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<Nut> cay(1);

    while (k--) {
        string mau;
        cin >> mau;

        int u = 0;

        for (char kiTu : mau) {
            int c = kiTu - '0';

            if (cay[u].con[c] == 0) {
                cay[u].con[c] = cay.size();
                cay.emplace_back();
            }

            u = cay[u].con[c];
        }

        cay[u].cam = true;
    }

    // Duyệt theo chiều rộng để tính liên kết và bổ sung các bước chuyển còn thiếu.
    queue<int> hangDoi;

    for (int v : cay[0].con) {
        if (v != 0) hangDoi.push(v);
    }

    while (!hangDoi.empty()) {
        int u = hangDoi.front();
        hangDoi.pop();

        int g = cay[u].lienKet;
        if (cay[g].cam) cay[u].cam = true;

        for (int c = 0; c < 2; c++) {
            int v = cay[u].con[c];

            if (v == 0) {
                cay[u].con[c] = cay[g].con[c];
            } else {
                cay[v].lienKet = cay[g].con[c];
                hangDoi.push(v);
            }
        }
    }

    vector<int> f(cay.size(), 0);
    f[0] = 1;

    for (int i = 0; i < n; i++) {
        vector<int> moi(cay.size(), 0);

        for (int u = 0; u < (int)cay.size(); u++) {
            if (f[u] == 0) continue;

            for (int v : cay[u].con) {
                if (!cay[v].cam) moi[v] = (moi[v] + f[u]) % MOD;
            }
        }

        f = move(moi);
    }

    long long ketQua = 0;
    for (int x : f) ketQua += x;

    cout << ketQua % MOD << endl;

    return 0;
}
