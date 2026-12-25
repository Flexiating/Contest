// Cách khác, O(n^2 * k): hai con trỏ trên đoạn thứ hai cho từng tập loại còn thiếu. Dùng đối chiếu test lớn.
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n; vector<int> a(n); map<string,int> id;
    for (int &v : a) { string s; cin >> s; v = id.emplace(s, (int)id.size()).first->second; }
    int k = id.size(), best = n;
    for (int l = 0; l < n; l++) {
        vector<char> have(k, 0); int miss = k;
        for (int r = l; r < n; r++) {
            if (have[a[r]]) continue;
            have[a[r]] = 1; miss--;
            if (r - l + 1 >= best) break;
            if (!miss) { best = r - l + 1; break; }
            vector<int> cnt(k, 0); int got = 0, s = r + 1;
            for (int e = r + 1; e < n; e++) {
                if (!have[a[e]] && cnt[a[e]]++ == 0) got++;
                while (got == miss) { best = min(best, r - l + 1 + e - s + 1); if (!have[a[s]] && --cnt[a[s]] == 0) got--; s++; }
            }
        }
    }
    cout << best << '\n';
}
