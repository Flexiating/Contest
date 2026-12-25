// Lễ hội Ẩm thực Đường phố. O(n^2 * k), k <= 50 là số loại món.
// Cố định đầu trái l của đoạn thứ nhất. Đoạn này chỉ nên dừng ở lần xuất hiện đầu tiên (tính từ l) của một loại.
// Xếp các loại theo thứ tự gặp từ l: dừng ở loại thứ i thì đoạn thứ hai phải chứa mọi loại đứng sau i.
// Với mỗi đầu trái s của đoạn thứ hai, duyệt i từ cuối về đầu và giữ lần gặp xa nhất từ s của các loại còn thiếu.
#include <bits/stdc++.h>
using namespace std;

int nxt[2005][50];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    map<string, int> id;
    for (int &v : a) {
        string s;
        cin >> s;
        v = id.emplace(s, (int)id.size()).first->second;
    }
    int k = id.size();
    const int INF = 1e6;
    for (int c = 0; c < k; c++) nxt[n][c] = INF;
    for (int i = n - 1; i >= 0; i--) {
        for (int c = 0; c < k; c++) nxt[i][c] = nxt[i + 1][c];
        nxt[i][a[i]] = i;
    }
    int best = n;
    for (int l = 0; l < n; l++) {
        if (l + 1 < n && a[l] == a[l + 1]) continue;  // bỏ quầy l vẫn đủ loại
        vector<pair<int, int>> ord;                   // (vị trí gặp đầu tiên, loại)
        for (int c = 0; c < k; c++)
            if (nxt[l][c] < INF) ord.push_back({nxt[l][c], c});
        if ((int)ord.size() < k) break;  // hai đoạn đều nằm từ l trở đi nên không thể đủ loại
        sort(ord.begin(), ord.end());
        best = min(best, ord[k - 1].first - l + 1);
        for (int s = l + 1; s < n; s++) {
            int far = s - 1;
            for (int i = k - 2; i >= 0; i--) {
                far = max(far, nxt[s][ord[i + 1].second]);
                if (far >= INF) break;
                best = min(best, (ord[i].first - l + 1) + (far - s + 1));
            }
        }
    }
    cout << best << '\n';
}
