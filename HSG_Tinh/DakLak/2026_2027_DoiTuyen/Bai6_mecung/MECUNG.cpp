// Mê cung - gộp các ô theo phần thưởng giảm dần, O(n^2 log n + q log n)
//
// Cho các ô xuất hiện theo giá trị giảm dần, mỗi ô được nối với các ô kề đã xuất hiện. Hai ô
// liên thông lần đầu khi thêm ô có giá trị w thì w chính là kết quả của chúng.
//
// Luôn gắn gốc của cây nhỏ vào gốc của cây lớn và ghi lại giá trị lúc gắn. Cây có độ sâu không
// quá log, và giá trị ghi trên đường từ một ô lên gốc giảm dần. Với mỗi câu hỏi, leo từ hai ô:
// luôn leo ở phía có giá trị gắn lớn hơn cho tới khi gặp nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n * n);
    for (int &x : a) cin >> x;

    vector<int> thuTu(n * n);
    iota(thuTu.begin(), thuTu.end(), 0);
    sort(thuTu.begin(), thuTu.end(), [&](int x, int y) { return a[x] > a[y]; });

    // ganLuc[x]: giá trị khi x được gắn vào cha; 0 nếu x là gốc.
    vector<int> cha(n * n), co(n * n, 1), ganLuc(n * n, 0);
    iota(cha.begin(), cha.end(), 0);

    vector<bool> daCo(n * n, false);

    auto goc = [&](int x) {
        while (cha[x] != x) x = cha[x];
        return x;
    };

    for (int o : thuTu) {
        daCo[o] = true;

        int ke[4] = {o >= n ? o - n : -1, o + n < n * n ? o + n : -1, o % n ? o - 1 : -1,
                     o % n < n - 1 ? o + 1 : -1};

        for (int b : ke) {
            if (b == -1 || !daCo[b]) continue;

            int x = goc(o), y = goc(b);
            if (x == y) continue;

            if (co[x] > co[y]) swap(x, y);
            cha[x] = y;
            co[y] += co[x];
            ganLuc[x] = a[o];
        }
    }

    while (q--) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;

        int p = (x - 1) * n + y - 1, r = (u - 1) * n + v - 1;
        int dapAn = INT_MAX;

        while (p != r) {
            if (ganLuc[p] < ganLuc[r]) swap(p, r);

            dapAn = ganLuc[p];
            p = cha[p];
        }

        cout << dapAn << '\n';
    }

    return 0;
}
