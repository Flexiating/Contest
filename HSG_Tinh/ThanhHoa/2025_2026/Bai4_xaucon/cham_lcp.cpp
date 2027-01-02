// Chậm: quy hoạch động độ dài chung của mọi cặp hậu tố, O(N^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;

    if (k == 1) {
        cout << n << endl;
        return 0;
    }

    vector<int> chung(n + 2, 0);
    int dapAn = -1;

    for (int i = n - 1; i >= 0; i--) {
        vector<int> dem(n + 2, 0);

        for (int j = 0; j < n; j++) {
            chung[j] = s[i] == s[j] ? chung[j + 1] + 1 : 0;
            dem[chung[j]]++;
        }

        // Độ dài d lớn nhất mà có ít nhất k hậu tố chung d kí tự với hậu tố i
        int tong = 0;

        for (int d = n; d >= 1; d--) {
            tong += dem[d];

            if (tong >= k) {
                dapAn = max(dapAn, d);
                break;
            }
        }
    }

    cout << dapAn << endl;

    return 0;
}
