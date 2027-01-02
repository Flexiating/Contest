// Lời giải trâu: tìm và xoá thẳng trên xâu, O(n * q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string s;
    cin >> n >> q >> s;

    while (q--) {
        int loai;
        cin >> loai;

        // min_element và max_element đều trả về vị trí trái nhất.
        if (loai == 0)
            s.erase(min_element(s.begin(), s.end()));
        else
            s.erase(max_element(s.begin(), s.end()));
    }

    cout << s << endl;

    return 0;
}
