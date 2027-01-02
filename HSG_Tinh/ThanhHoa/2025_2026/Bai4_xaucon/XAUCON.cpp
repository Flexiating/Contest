// Xâu con - automat hậu tố, O(26 N)
//
// Mỗi trạng thái của automat hậu tố ứng với một nhóm xâu con có cùng tập vị trí kết thúc,
// xâu dài nhất trong nhóm có độ dài dai[v], số lần xuất hiện là soLan[v].
// Đáp án là dai[v] lớn nhất trong các trạng thái có soLan[v] >= K.

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;

int chuyen[MAXN][26];
int lienKet[MAXN];
int dai[MAXN];
int soLan[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    string s;
    cin >> n >> k >> s;

    memset(chuyen, -1, sizeof(chuyen));
    lienKet[0] = -1;

    int soTrangThai = 1;
    int cuoi = 0;

    for (char kiTu : s) {
        int c = kiTu - 'A';
        int moi = soTrangThai++;

        dai[moi] = dai[cuoi] + 1;
        soLan[moi] = 1;

        int p = cuoi;

        while (p != -1 && chuyen[p][c] == -1) {
            chuyen[p][c] = moi;
            p = lienKet[p];
        }

        if (p == -1) {
            lienKet[moi] = 0;
        } else {
            int q = chuyen[p][c];

            if (dai[q] == dai[p] + 1) {
                lienKet[moi] = q;
            } else {
                // Tách trạng thái q
                int banSao = soTrangThai++;

                memcpy(chuyen[banSao], chuyen[q], sizeof(chuyen[q]));
                dai[banSao] = dai[p] + 1;
                lienKet[banSao] = lienKet[q];
                soLan[banSao] = 0;

                while (p != -1 && chuyen[p][c] == q) {
                    chuyen[p][c] = banSao;
                    p = lienKet[p];
                }

                lienKet[q] = lienKet[moi] = banSao;
            }
        }

        cuoi = moi;
    }

    // Cộng dồn số lần xuất hiện, từ trạng thái dài tới trạng thái ngắn
    vector<int> thuTu(soTrangThai);
    iota(thuTu.begin(), thuTu.end(), 0);

    sort(thuTu.begin(), thuTu.end(), [](int x, int y) {
        return dai[x] > dai[y];
    });

    int dapAn = -1;

    for (int v : thuTu) {
        if (v == 0) continue;

        if (soLan[v] >= k) dapAn = max(dapAn, dai[v]);
        soLan[lienKet[v]] += soLan[v];
    }

    cout << dapAn << endl;

    return 0;
}
