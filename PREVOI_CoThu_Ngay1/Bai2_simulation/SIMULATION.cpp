#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static void moFile() {
    if (FILE *f = fopen("SIMULATION.INP", "r")) { fclose(f); freopen("SIMULATION.INP", "r", stdin); freopen("SIMULATION.OUT", "w", stdout); }
}
// O((N + M) log (N + M)). Mọi toạ độ đỉnh đều lẻ nên không đỉnh nào nằm trên trục; xử lý riêng từng trục.
// Phần trước con trỏ: vị trí tuyệt đối và số lần cắt đã biết. Phần sau con trỏ: lấy điểm cuối làm gốc, đỉnh j có
// toạ độ f_j = -(v_{j+1} + ... + v_N), không phụ thuộc các vector trước đó. Đoạn (f_{j-1}, f_j) cắt trục
// khi và chỉ khi min < q < max với q = -(vị trí tuyệt đối của điểm cuối). Đếm bằng cây Fenwick trên toạ độ đã nén.
int N, Q;
struct Axis {
    vector<int> v, xs, bit; int f = 0, pre = 1; ll cnt = 0;  // f = f_ptr; pre = toạ độ đỉnh ptr-1; cnt = số lần cắt của các đoạn trước ptr
    int id(int x) { return lower_bound(xs.begin(), xs.end(), x) - xs.begin() + 1; }
    void add(int x, int d) { for (int i = id(x); i < (int)bit.size(); i += i & -i) bit[i] += d; }
    void edge(int a, int b, int d) { add(min(a, b), d); add(max(a, b), -d); }
    static bool cross(int a, int b) { return (a > 0) != (b > 0); }
    void prepare(const vector<array<int, 3>> &op, int k) {   // chạy thử để biết trước mọi toạ độ f
        vector<int> w = v; int s = 0; xs.push_back(0);
        for (int i = N; i >= 1; i--) { s -= w[i]; xs.push_back(s); }
        int p = 1, g = s + w[1];
        for (auto &o : op) {
            if (o[0] == 'F' && p < N) g += w[++p];
            else if (o[0] == 'B' && p > 1) { g -= w[p--]; xs.push_back(g); }
            else if (o[0] == 'C') w[p] = o[k];
        }
        sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end()); bit.assign(xs.size() + 1, 0);
        for (int i = N; i >= 2; i--) { edge(f, f - v[i], 1); f -= v[i]; }
    }
    void F(int p) { cnt += cross(pre, pre + v[p]); pre += v[p]; edge(f, f + v[p + 1], -1); f += v[p + 1]; }
    void B(int p) { edge(f, f - v[p], 1); f -= v[p]; pre -= v[p - 1]; cnt -= cross(pre, pre + v[p - 1]); }
    ll ask(int p) {
        int cur = pre + v[p], q = f - cur; ll r = cnt + cross(pre, cur);
        for (int i = lower_bound(xs.begin(), xs.end(), q) - xs.begin(); i; i -= i & -i) r += bit[i];
        return r;
    }
} A[2];
int main() {
    moFile();
    scanf("%d", &N);
    for (auto &a : A) a.v.resize(N + 1);
    for (int i = 1; i <= N; i++) scanf("%d %d", &A[0].v[i], &A[1].v[i]);
    scanf("%d", &Q);
    vector<array<int, 3>> op(Q);
    for (auto &o : op) { char c; scanf(" %c", &c); o[0] = c; if (c == 'C') scanf("%d %d", &o[1], &o[2]); }
    A[0].prepare(op, 1); A[1].prepare(op, 2);
    int p = 1;
    for (auto &o : op) {
        if (o[0] == 'F' && p < N) { A[0].F(p); A[1].F(p); p++; }
        else if (o[0] == 'B' && p > 1) { A[0].B(p); A[1].B(p); p--; }
        else if (o[0] == 'C') { A[0].v[p] = o[1]; A[1].v[p] = o[2]; }
        else if (o[0] == 'Q') printf("%lld\n", A[0].ask(p) + A[1].ask(p));
    }
}
