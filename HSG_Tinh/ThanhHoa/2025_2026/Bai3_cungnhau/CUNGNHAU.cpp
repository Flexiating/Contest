// Nguyên tố cùng nhau - sàng theo bội, O(V log V) với V = 10^6
//
// Với mỗi d, xem trong B có số nào chia hết cho d không. Số a_i hỏng khi có một ước d > 1 của
// nó cũng là ước của một số trong B. Chỉ cần xét d là số nguyên tố.
//
// Với mỗi số nguyên tố p có bội trong B, đánh dấu mọi bội của p là hỏng.

#include <bits/stdc++.h>
using namespace std;

const int V = 1000000;

bool coTrongB[V + 1];
bool laHopSo[V + 1];
bool hong[V + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n);
    for (int &x : a) cin >> x;

    for (int j = 0; j < m; j++) {
        int b;
        cin >> b;
        coTrongB[b] = true;
    }

    for (int p = 2; p <= V; p++) {
        if (laHopSo[p]) continue;

        bool chiaHetB = false;

        for (int x = p; x <= V; x += p) {
            if (x > p) laHopSo[x] = true;
            if (coTrongB[x]) chiaHetB = true;
        }

        if (!chiaHetB) continue;

        for (int x = p; x <= V; x += p) hong[x] = true;
    }

    int dapAn = 0;

    for (int x : a) {
        if (!hong[x]) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
