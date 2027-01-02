// Số kỳ diệu - tìm kiếm nhị phân, O(log N)
//
// x^3 - x = (x - 1) * x * (x + 1) là tích ba số liên tiếp nên luôn chia hết cho 6. Chỉ còn
// điều kiện x^2 + x < N, vậy cần tìm x lớn nhất thoả mãn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;

    long long trai = 0, phai = 1000000000;    // x = 10^9 chắc chắn không thoả mãn

    while (phai - trai > 1) {
        long long giua = (trai + phai) / 2;

        if (giua * giua + giua < n)
            trai = giua;
        else
            phai = giua;
    }

    cout << trai << endl;

    return 0;
}
