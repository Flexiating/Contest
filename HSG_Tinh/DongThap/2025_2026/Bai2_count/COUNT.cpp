// Bộ ba số nguyên - O(N log N)
//
// Cố định phần tử đứng giữa j: số bộ ba là (số phần tử nhỏ hơn a[j] đứng
// trước) nhân (số phần tử lớn hơn a[j] đứng sau). Nén giá trị rồi đếm bằng
// cây Fenwick.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    vector<int> giaTri = a;
    sort(giaTri.begin(), giaTri.end());

    vector<int> fenwick(n + 1, 0);
    long long dapAn = 0;

    for (int j = 0; j < n; j++) {
        int hang = lower_bound(giaTri.begin(), giaTri.end(), a[j]) - giaTri.begin();
        int soBangHoacNho = upper_bound(giaTri.begin(), giaTri.end(), a[j]) - giaTri.begin();

        // Các phần tử đứng trước: nhỏ hơn a[j], và không lớn hơn a[j].
        long long nhoHon = 0, khongLon = 0;

        for (int i = hang; i > 0; i -= i & -i) nhoHon += fenwick[i];
        for (int i = soBangHoacNho; i > 0; i -= i & -i) khongLon += fenwick[i];

        long long lonDungTruoc = j - khongLon;
        long long lonDungSau = (n - soBangHoacNho) - lonDungTruoc;

        dapAn += nhoHon * lonDungSau;

        for (int i = hang + 1; i <= n; i += i & -i) fenwick[i]++;
    }

    cout << dapAn << '\n';

    return 0;
}
