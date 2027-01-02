// SAI: chỉ xét các cặp có tổng bằng nhau, tức là luôn coi K = 0.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;
    sort(a.begin(), a.end());

    unordered_map<long long, int> dem;
    int kq = 0;
    map<long long, int> c;
    for (long long x : a) c[x]++;

    vector<pair<long long, int>> v(c.begin(), c.end());
    for (size_t i = 0; i < v.size(); i++) {
        for (size_t j = i; j < v.size(); j++) {
            int g = i == j ? v[i].second / 2 : min(v[i].second, v[j].second);
            kq = max(kq, dem[v[i].first + v[j].first] += g);
        }
    }

    cout << kq << endl;

    return 0;
}
