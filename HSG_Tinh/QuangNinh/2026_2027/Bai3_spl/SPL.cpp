// Chia dãy - phần không chính phương và tham lam, O(n + A log A)
//
// Viết a = g * h^2 với g không chia hết cho bình phương nào lớn hơn 1. Tích hai số là số chính phương khi và chỉ khi hai
// giá trị g của chúng bằng nhau. Vậy mỗi đoạn cần có các giá trị g khác nhau từng đôi.
//
// Kéo dài đoạn hiện tại tới khi gặp giá trị g đã có trong đoạn thì mới mở đoạn mới, cách này cho ít đoạn nhất.

#include <bits/stdc++.h>
using namespace std;

const int MAX_A = 1000000;

int phanLe[MAX_A + 1], viTriCuoi[MAX_A + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 1; i <= MAX_A; i++) phanLe[i] = i;

    // Duyệt h tăng dần, lần ghi cuối cùng ứng với h lớn nhất có h^2 là ước của số đó.
    for (int h = 2; h * h <= MAX_A; h++) {
        for (int k = 1; k * h * h <= MAX_A; k++) phanLe[k * h * h] = k;
    }

    int n;
    cin >> n;

    int soDoan = 1, dauDoan = 1;

    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;

        int g = phanLe[a];
        if (viTriCuoi[g] >= dauDoan) {
            soDoan++;
            dauDoan = i;
        }
        viTriCuoi[g] = i;
    }

    cout << soDoan << '\n';

    return 0;
}
