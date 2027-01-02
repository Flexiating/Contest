// Bản nhạc hoàn hảo - tổng cộng dồn, O(N)
//
// Hai loại đàn xen kẽ nhau, nên một dãy liên tiếp có số đoạn của hai loại đàn bằng
// nhau khi và chỉ khi độ dài của nó chẵn. Cần tổng lớn nhất của một dãy liên tiếp
// có độ dài chẵn và ít nhất là 4.
//
// Với mỗi vị trí cuối r, cần tong[l] nhỏ nhất với l cùng tính chẵn lẻ với r, l <= r - 4.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> tong(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> tong[i];
        tong[i] += tong[i - 1];
    }

    long long nhoNhat[2] = {LLONG_MAX, LLONG_MAX};    // theo tính chẵn lẻ của l
    long long totNhat = LLONG_MIN;

    for (int r = 4; r <= n; r++) {
        int loai = r % 2;

        nhoNhat[loai] = min(nhoNhat[loai], tong[r - 4]);
        totNhat = max(totNhat, tong[r] - nhoNhat[loai]);
    }

    cout << totNhat << endl;

    return 0;
}
