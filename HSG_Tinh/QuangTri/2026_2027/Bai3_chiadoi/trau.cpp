// Trâu: với mỗi vị trí đầu, kéo dài xâu con và đếm số chữ cái xuất hiện lẻ lần, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    long long ketQua = 0;
    for (size_t i = 0; i < s.size(); i++) {
        vector<int> dem(26);
        int le = 0;

        for (size_t j = i; j < s.size(); j++) {
            le += (++dem[s[j] - 'a'] % 2) ? 1 : -1;
            ketQua += le == 0;
        }
    }

    cout << ketQua << '\n';
    return 0;
}
