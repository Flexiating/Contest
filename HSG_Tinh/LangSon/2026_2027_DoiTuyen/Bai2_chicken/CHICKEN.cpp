// Gà an toàn - bao lồi và tìm kiếm nhị phân, O((n + k) log n)
//
// Bao lồi của các con chó có thể chia thành các tam giác, nên một con gà an toàn khi và chỉ khi nó nằm trong hoặc trên cạnh
// của bao lồi. Nếu mọi con chó thẳng hàng thì không có tam giác nào, kết quả là 0.
//
// Bao lồi tách thành đường dưới và đường trên, cả hai tăng theo hoành độ. Con gà có hoành độ x nằm trong bao lồi khi nó không
// ở dưới cạnh của đường dưới và không ở trên cạnh của đường trên tại x.

#include <bits/stdc++.h>
using namespace std;

typedef pair<long long, long long> Diem;

long long tichCheo(const Diem &a, const Diem &b, const Diem &c) {
    return (b.first - a.first) * (c.second - a.second) - (b.second - a.second) * (c.first - a.first);
}

// Đường bao phía dưới (dau = 1) hoặc phía trên (dau = -1).
vector<Diem> duongBao(const vector<Diem> &p, int dau) {
    vector<Diem> bao;
    for (const Diem &d : p) {
        while (bao.size() >= 2 && dau * tichCheo(bao[bao.size() - 2], bao.back(), d) <= 0) bao.pop_back();
        bao.push_back(d);
    }
    return bao;
}

// Điểm d có nằm đúng phía của đường bao không (kể cả nằm trên đường)?
bool dungPhia(const vector<Diem> &bao, const Diem &d, int dau) {
    if (d < bao.front() || bao.back() < d) return false;

    int i = upper_bound(bao.begin(), bao.end(), d) - bao.begin();
    if (i == (int)bao.size()) return true;   // d trùng với đỉnh cuối

    return dau * tichCheo(bao[i - 1], bao[i], d) >= 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Diem> cho(n);
    for (Diem &d : cho) cin >> d.first >> d.second;
    sort(cho.begin(), cho.end());

    vector<Diem> duoi = duongBao(cho, 1), tren = duongBao(cho, -1);
    bool thangHang = duoi.size() <= 2 && tren.size() <= 2;

    int k, anToan = 0;
    cin >> k;
    while (k--) {
        Diem d;
        cin >> d.first >> d.second;
        if (!thangHang && dungPhia(duoi, d, 1) && dungPhia(tren, d, -1)) anToan++;
    }

    cout << anToan << '\n';

    return 0;
}
