// Trâu: quay lui tô màu từng cạnh, kiểm tra mỗi ô khi đã đủ bốn cạnh.

#include <bits/stdc++.h>
using namespace std;

int r, c;
long long dem = 0;
int ngang[20][20], doc[20][20];    // cạnh trên của ô (i, j) và cạnh trái của ô (i, j)

bool dung(int i, int j) {
    int so[3] = {0, 0, 0};
    so[ngang[i][j]]++;
    so[ngang[i + 1][j]]++;
    so[doc[i][j]]++;
    so[doc[i][j + 1]]++;

    for (int x : so) {
        if (x != 0 && x != 2) return false;
    }

    return true;
}

// Lần lượt tô: cạnh trái của hàng i, rồi với mỗi ô tô cạnh trên (nếu i = 0), cạnh phải, cạnh dưới
void oTiep(int i, int j);

void toO(int i, int j) {
    for (int phai = 0; phai < 3; phai++) {
        for (int duoi = 0; duoi < 3; duoi++) {
            doc[i][j + 1] = phai;
            ngang[i + 1][j] = duoi;
            if (dung(i, j)) oTiep(i, j + 1);
        }
    }
}

void oTiep(int i, int j) {
    if (j == c) {
        i++;
        j = 0;
    }

    if (i == r) {
        dem++;
        return;
    }

    for (int trai = 0; trai < (j == 0 ? 3 : 1); trai++) {
        if (j == 0) doc[i][0] = trai;

        for (int tren = 0; tren < (i == 0 ? 3 : 1); tren++) {
            if (i == 0) ngang[0][j] = tren;
            toO(i, j);
        }
    }
}

int main() {
    cin >> r >> c;

    oTiep(0, 0);

    cout << dem % 1000000007 << endl;

    return 0;
}
