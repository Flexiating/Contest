// Lời giải trâu: thử mọi cách chọn k vị trí, rồi sắp các giá trị ở đó tăng dần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<int> x(n);
    for (int &v : x) cin >> v;

    vector<int> chon(n, 0);
    fill(chon.begin(), chon.begin() + k, 1);

    vector<int> totNhat = x;

    do {
        vector<int> giaTri;
        for (int i = 0; i < n; i++)
            if (chon[i]) giaTri.push_back(x[i]);

        sort(giaTri.begin(), giaTri.end());

        vector<int> y = x;
        for (int i = 0, j = 0; i < n; i++)
            if (chon[i]) y[i] = giaTri[j++];

        totNhat = min(totNhat, y);
    } while (prev_permutation(chon.begin(), chon.end()));

    for (int i = 0; i < n; i++) cout << totNhat[i] << " \n"[i == n - 1];

    return 0;
}
