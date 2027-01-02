// Mã kiểm soát - automat hậu tố, O(N log N)
//
// Mỗi trạng thái của automat hậu tố ứng với một nhóm đoạn có cùng tập vị trí kết thúc. Trong nhóm chỉ cần xét đoạn
// dài nhất. Với mỗi trạng thái, tính số lần xuất hiện và vị trí kết thúc cuối cùng, rồi chọn theo thứ tự:
// nhiều lần nhất, dài nhất, kết thúc muộn nhất.
//
// Các số lên tới 10^9 nên các cạnh chuyển của mỗi trạng thái được lưu trong map.

#include <bits/stdc++.h>
using namespace std;

struct TrangThai {
    map<int, int> chuyen;
    int lienKet = -1;
    int dai = 0;
    int soLan = 0;
    int cuoi = 0;    // vị trí kết thúc muộn nhất
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<TrangThai> sam(1);
    sam.reserve(2 * n + 2);
    int truoc = 0;

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;

        int moi = sam.size();
        sam.emplace_back();
        sam[moi].dai = i;
        sam[moi].soLan = 1;
        sam[moi].cuoi = i;

        int p = truoc;

        while (p != -1 && !sam[p].chuyen.count(x)) {
            sam[p].chuyen[x] = moi;
            p = sam[p].lienKet;
        }

        if (p == -1) {
            sam[moi].lienKet = 0;
        } else {
            int q = sam[p].chuyen[x];

            if (sam[q].dai == sam[p].dai + 1) {
                sam[moi].lienKet = q;
            } else {
                // Tách trạng thái q
                int banSao = sam.size();
                sam.push_back(sam[q]);
                sam[banSao].dai = sam[p].dai + 1;
                sam[banSao].soLan = 0;

                while (p != -1 && sam[p].chuyen.count(x) && sam[p].chuyen[x] == q) {
                    sam[p].chuyen[x] = banSao;
                    p = sam[p].lienKet;
                }

                sam[q].lienKet = sam[moi].lienKet = banSao;
            }
        }

        truoc = moi;
    }

    vector<int> thuTu(sam.size());
    iota(thuTu.begin(), thuTu.end(), 0);
    sort(thuTu.begin(), thuTu.end(), [&](int x, int y) { return sam[x].dai > sam[y].dai; });

    array<int, 3> totNhat = {0, 0, 0};    // (số lần, độ dài, vị trí kết thúc)

    for (int v : thuTu) {
        if (v == 0) continue;

        totNhat = max(totNhat, {sam[v].soLan, sam[v].dai, sam[v].cuoi});

        TrangThai &cha = sam[sam[v].lienKet];
        cha.soLan += sam[v].soLan;
        cha.cuoi = max(cha.cuoi, sam[v].cuoi);
    }

    cout << totNhat[2] - totNhat[1] + 1 << ' ' << totNhat[2] << endl;

    return 0;
}
