// HEDGEHOG - Nhim, Tao, Le. O(N log N + N * L / 64), L la so qua toi da.
//
// Nhim di qua cac qua theo mot day ma ca x lan y deu khong giam: day dai nhat la chuoi dai nhat
// theo quan he "troi". Goi rank(p) = do dai chuoi dai nhat ket thuc tai p.
// * Cac qua cung rank la mot antichain: sap theo x tang thi y giam.
// * Chuoi dai nhat (do dai L) lay dung mot qua o moi rank 1..L.
// * Cac qua rank k bi q (rank k + 1) troi la mot doan lien tiep trong antichain rank k, va hai dau
//   doan khong giam khi q di theo x tang -> cua so truot.
// Tap gia tri (so tao - so le) dat duoc khong nhat thiet la mot khoang lien tuc, nen moi qua giu
// bitset cac gia tri dat duoc cua chuoi dai nhat ket thuc o do. Bitset cua q = OR cac bitset trong
// cua so (hang doi hai ngan xep), dich 1 theo loai qua. Chi giu cac qua nam tren mot chuoi dai nhat.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;

static inline int readInt() {
    int c = getchar_unlocked();
    while (c < '0' || c > '9') c = getchar_unlocked();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar_unlocked(); }
    return x;
}

int main() {
    int n = readInt();
    vector<int> X(n), Y(n), V(n);
    for (int i = 0; i < n; i++) { X[i] = readInt(); Y[i] = readInt(); V[i] = readInt() == 1 ? 1 : -1; }
    int maxY = *max_element(Y.begin(), Y.end());

    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return X[a] != X[b] ? X[a] < X[b] : Y[a] < Y[b]; });
    vector<int> rk(n), dn(n), fw(maxY + 2);
    fill(fw.begin(), fw.end(), 0);
    for (int i : ord) {  // rank: chuoi dai nhat ket thuc tai i (Fenwick max theo y)
        int best = 0;
        for (int j = Y[i]; j > 0; j -= j & -j) best = max(best, fw[j]);
        rk[i] = best + 1;
        for (int j = Y[i]; j <= maxY; j += j & -j) fw[j] = max(fw[j], rk[i]);
    }
    fill(fw.begin(), fw.end(), 0);
    for (int k = n - 1; k >= 0; k--) {  // dn: chuoi dai nhat bat dau tai i
        int i = ord[k], best = 0, yy = maxY + 1 - Y[i];
        for (int j = yy; j > 0; j -= j & -j) best = max(best, fw[j]);
        dn[i] = best + 1;
        for (int j = yy; j <= maxY; j += j & -j) fw[j] = max(fw[j], dn[i]);
    }
    int L = *max_element(rk.begin(), rk.end());
    vector<vector<int>> layer(L + 1);
    for (int i : ord) if (rk[i] + dn[i] - 1 == L) layer[rk[i]].push_back(i);  // da theo x tang

    // Bitset rank k: gia tri d trong [-k, k], chi so d + k, rong 2k + 1 bit.
    auto words = [](int k) { return (2 * k + 1 + 63) / 64; };
    vector<u64> prev, cur;  // bitset cua cac qua o rank truoc / hien tai, noi lien
    {
        int w = words(1);
        prev.assign(layer[1].size() * w, 0);
        for (size_t i = 0; i < layer[1].size(); i++) prev[i * w] |= 1ULL << (1 + V[layer[1][i]]);
    }
    vector<u64> front, backOr, agg;
    vector<int> frontIdx, back;
    for (int k = 2; k <= L; k++) {
        const vector<int> &P = layer[k - 1], &Q = layer[k];
        int wp = words(k - 1), wk = words(k);
        cur.assign(Q.size() * wk, 0);
        front.clear(); frontIdx.clear(); back.clear();
        backOr.assign(wp, 0); agg.assign(wp, 0);
        int lo = 0, hi = -1;
        for (size_t qi = 0; qi < Q.size(); qi++) {
            int q = Q[qi];
            while (hi + 1 < (int)P.size() && X[P[hi + 1]] <= X[q]) {  // day vao cuoi cua so
                hi++; back.push_back(hi);
                for (int w = 0; w < wp; w++) backOr[w] |= prev[(size_t)hi * wp + w];
            }
            while (Y[P[lo]] > Y[q]) {  // bo dau cua so
                if (frontIdx.empty()) {  // chuyen ngan sau sang ngan truoc, tinh OR hau to
                    size_t cnt = back.size();
                    front.assign(cnt * wp, 0); frontIdx.assign(cnt, 0);
                    for (size_t r = 0; r < cnt; r++) {  // front[r] = OR cua back[cnt-1-r .. cnt-1]; dinh = r lon nhat = phan tu nho nhat
                        int j = back[cnt - 1 - r];
                        frontIdx[r] = j;
                        for (int w = 0; w < wp; w++)
                            front[r * wp + w] = prev[(size_t)j * wp + w] | (r ? front[(r - 1) * wp + w] : 0);
                    }
                    back.clear(); fill(backOr.begin(), backOr.end(), 0);
                }
                frontIdx.pop_back(); front.resize(frontIdx.size() * wp);
                lo++;
            }
            for (int w = 0; w < wp; w++) agg[w] = backOr[w] | (frontIdx.empty() ? 0 : front[(frontIdx.size() - 1) * wp + w]);
            // chi so cu d + (k-1) -> moi d + v + k = cu + 1 + v: dich trai 2 (tao) hoac 0 (le)
            u64 *dst = &cur[qi * wk];
            if (V[q] == 1) {
                for (int w = 0; w < wk; w++) {
                    u64 a = w < wp ? agg[w] : 0, b = (w >= 1 && w - 1 < wp) ? agg[w - 1] : 0;
                    dst[w] = (a << 2) | (b >> 62);
                }
            } else {
                for (int w = 0; w < wp; w++) dst[w] = agg[w];
            }
        }
        prev.swap(cur);
    }
    int w = words(L), best = INT_MAX;
    vector<u64> all(w, 0);
    for (size_t i = 0; i < layer[L].size(); i++) for (int j = 0; j < w; j++) all[j] |= prev[i * w + j];
    for (int idx = 0; idx <= 2 * L; idx++) if (all[idx >> 6] >> (idx & 63) & 1) best = min(best, abs(idx - L));
    printf("%d %d\n", L, best);
}
