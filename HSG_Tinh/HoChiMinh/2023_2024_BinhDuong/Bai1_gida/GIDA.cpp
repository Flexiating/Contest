// Giao đấu - tham lam, O(n log n)
//
// Sắp cả hai đội theo trình độ tăng dần. Lần lượt xét từng người của đội chủ nhà, từ
// yếu tới mạnh: nếu thắng được đối thủ yếu nhất còn lại thì cho gặp đối thủ đó, nếu
// không thì người này không thắng được ai.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> khach(n), chuNha(n);
    for (int &x : khach) cin >> x;
    for (int &x : chuNha) cin >> x;

    sort(khach.begin(), khach.end());
    sort(chuNha.begin(), chuNha.end());

    int soTranThang = 0;    // cũng là số đối thủ yếu nhất đã có người gặp

    for (int x : chuNha) {
        if (x > khach[soTranThang]) soTranThang++;
    }

    cout << soTranThang << endl;

    return 0;
}
