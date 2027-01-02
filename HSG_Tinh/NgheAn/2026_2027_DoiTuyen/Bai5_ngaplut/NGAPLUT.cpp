// Ngập lụt - ngăn xếp đơn điệu và tìm kiếm nhị phân, O((N + Q) log N)
//
// Khi chưa nâng núi: nước chỉ sang phải, nên để nước tới được núi j thì mọi núi i < j phải
// được đổ đầy tới độ cao max(H_i .. H_j). Lượng nước cần là
//     C_j = tổng (max(H_i .. H_j) - H_i) với i < j.
// Núi j bị ngập khi W > C_j. Các giá trị C_j không giảm.
//
// Khi có K đô la: muốn núi j không bị ngập thì nâng các núi để C_j lớn nhất. C_j là tổng của
// các hàm max trừ đi một hàm bậc nhất, tức là hàm lồi theo các mức nâng, nên lớn nhất khi
// dồn cả K cho một núi p <= j. Chỉ cần xét các núi p cao hơn hẳn mọi núi từ p + 1 tới j (nếu
// không, nâng núi cao hơn ở phía sau luôn tốt hơn). Đó chính là ngăn xếp đơn điệu.
//
// Phần tăng thêm khi nâng p chỉ phụ thuộc các núi từ 1 tới p, nên được tính lúc đưa p vào
// ngăn xếp:
//     loi(p) = tổng (H_p + K - max(H_i .. H_p)) trên các i < p có giá trị này dương.
//
// Kết quả của W là j - 1, với j là núi đầu tiên có C_j + loi lớn nhất trong ngăn xếp >= W.

#include <bits/stdc++.h>
using namespace std;

struct Khoi {
    long long cao;       // max(H_i .. H_j) của các i trong khối
    long long soNui;     // tổng số núi từ đáy ngăn xếp tới hết khối này
    long long tongCao;   // tổng các giá trị max từ đáy ngăn xếp tới hết khối này
    long long loi;       // phần tăng lớn nhất khi nâng một núi trong ngăn xếp tới khối này
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> h(n + 1);
    for (int i = 1; i <= n; i++) cin >> h[i];

    int q;
    long long k;
    cin >> q >> k;

    vector<Khoi> nganXep = {{LLONG_MAX, 0, 0, 0}};
    vector<long long> nguong(n + 1, 0);    // nước nhiều hơn mức này thì không giữ được trước núi j
    long long tongH = 0;

    for (int j = 1; j <= n; j++) {
        tongH += h[j];

        while (nganXep.size() > 1 && nganXep.back().cao <= h[j]) nganXep.pop_back();

        Khoi duoi = nganXep.back();
        long long tongCao = duoi.tongCao + (j - duoi.soNui) * h[j];

        // Tìm khối đầu tiên thấp hơn h[j] + k. Từ khối đó tới núi j, các núi được lợi.
        int trai = 0, phai = nganXep.size();

        while (phai - trai > 1) {
            int giua = (trai + phai) / 2;

            if (nganXep[giua].cao < h[j] + k)
                phai = giua;
            else
                trai = giua;
        }

        const Khoi &cao = nganXep[trai];
        long long loi = (h[j] + k) * (j - cao.soNui) - (tongCao - cao.tongCao) - k;

        nganXep.push_back({h[j], j, tongCao, max(duoi.loi, loi)});

        long long can = tongCao - tongH + nganXep.back().loi;
        nguong[j] = max(nguong[j - 1], can);
    }

    nguong[1] = 0;    // núi đầu tiên luôn bị ngập

    for (int i = 0; i < q; i++) {
        long long w;
        cin >> w;

        int j = lower_bound(nguong.begin() + 1, nguong.end(), w) - nguong.begin();
        cout << j - 1 << " \n"[i == q - 1];
    }

    return 0;
}
