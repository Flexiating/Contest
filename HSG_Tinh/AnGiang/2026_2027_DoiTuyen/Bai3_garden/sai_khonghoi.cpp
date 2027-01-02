// SAI: tham lam ghép với bồn gần nhất bên trái, không đổi lại lựa chọn cũ.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, x, y, z, t = 0;
    cin >> n >> x >> y >> z;
    vector<long long> k;
    int d = 0;
    for (int i = 1; i <= n; i++) {
        int a, b;
        cin >> a >> b;
        for (; a != b; a < b ? a++ : b++) {
            int s = a < b ? -1 : 1;
            if (!k.empty() && d == -s && z * (i - k.back()) < x + y) t += z * (i - k.back()), k.pop_back();
            else { if (k.empty() || d == s) d = s, k.push_back(i); else t += s < 0 ? x : y; }
        }
    }
    cout << t + (long long) k.size() * (d < 0 ? x : y) << '\n';
}
