// SAI: bỏ luôn các robot cao bằng robot mới khỏi ngăn xếp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> s;
    long long kq = 0;
    while (n--) {
        int h;
        cin >> h;
        while (!s.empty() && s.back() <= h) kq++, s.pop_back();
        kq += !s.empty();
        s.push_back(h);
    }
    cout << kq << '\n';
}
