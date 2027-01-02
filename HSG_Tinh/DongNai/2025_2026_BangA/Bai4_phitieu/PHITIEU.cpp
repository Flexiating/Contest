// Phi tiêu - O((K + N) * (N + M))
//
// Đi ngược thời gian: bắt đầu từ bảng sau K lần ném rồi trả lại từng bóng.
// Kết quả chỉ tăng dần. Khi trả lại bóng ở (r, c), hình vuông lớn hơn nếu có
// thì phải chứa ô này.
//
// Giữ len[i][j], xuong[i][j]: số bóng còn nguyên liên tiếp từ ô (i, j) đi lên
// và đi xuống. Muốn có hình vuông cạnh s cắt hàng r, cần s cột liên tiếp mà
//     min(len[r]) + min(xuong[r]) - 1 >= s.
// Tìm min trên cửa sổ trượt bằng hàng đợi đơn điệu.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 355;

int n, m;
bool con[MAX][MAX];
int len[MAX][MAX], xuong[MAX][MAX];

void tinhCot(int c) {
    for (int i = 1; i <= n; i++) len[i][c] = con[i][c] ? len[i - 1][c] + 1 : 0;
    for (int i = n; i >= 1; i--) xuong[i][c] = con[i][c] ? xuong[i + 1][c] + 1 : 0;
}

bool coHinhVuong(int r, int s) {
    if (s > n || s > m) return false;

    deque<int> minLen, minXuong;

    for (int j = 1; j <= m; j++) {
        while (!minLen.empty() && len[r][minLen.back()] >= len[r][j]) minLen.pop_back();
        while (!minXuong.empty() && xuong[r][minXuong.back()] >= xuong[r][j]) minXuong.pop_back();

        minLen.push_back(j);
        minXuong.push_back(j);

        if (minLen.front() <= j - s) minLen.pop_front();
        if (minXuong.front() <= j - s) minXuong.pop_front();

        if (j >= s && len[r][minLen.front()] + xuong[r][minXuong.front()] - 1 >= s) return true;
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> n >> m >> k;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) con[i][j] = true;
    }

    vector<pair<int, int>> nem(k);
    vector<bool> trung(k);   // lần ném này có làm vỡ bóng mới không

    for (int i = 0; i < k; i++) {
        auto &[r, c] = nem[i];
        cin >> r >> c;

        trung[i] = con[r][c];
        con[r][c] = false;
    }

    for (int c = 1; c <= m; c++) tinhCot(c);

    // Hình vuông lớn nhất của bảng cuối cùng.
    int canh = 0;

    for (int r = 1; r <= n; r++) {
        while (coHinhVuong(r, canh + 1)) canh++;
    }

    vector<int> dapAn(k);

    for (int i = k - 1; i >= 0; i--) {
        dapAn[i] = canh;

        if (!trung[i]) continue;

        auto [r, c] = nem[i];

        con[r][c] = true;
        tinhCot(c);

        while (coHinhVuong(r, canh + 1)) canh++;
    }

    for (int x : dapAn) cout << x << '\n';

    return 0;
}
