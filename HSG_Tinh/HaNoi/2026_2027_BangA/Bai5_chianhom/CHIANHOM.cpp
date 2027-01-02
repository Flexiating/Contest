// Chia nhóm - O(N log N)
//
// Một giá trị nằm ở từ 3 nhóm trở lên khi và chỉ khi có một nhóm [l, r]
// chứa nó, mà trước l và sau r đều còn nó. Vậy chỉ cần từng nhóm hợp lệ:
// không có giá trị v nào trong [l, r] với dau[v] < l và cuoi[v] > r.
//
// Gọi f[r] là số nhóm nhiều nhất khi chia A[1..r]:
//     f[r] = max(f[l-1]) + 1 với [l, r] hợp lệ.
//
// Với r cố định, mỗi giá trị v đã gặp và sẽ còn gặp lại cấm các l trong
// đoạn (dau[v], lần gặp gần nhất của v]. Cây phân đoạn giữ số lần mỗi l
// bị cấm; đáp án lấy từ các l có số lần bị cấm bằng 0. Vị trí l = 1 không
// bao giờ bị cấm, nên số lần cấm nhỏ nhất luôn là 0.

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int cam[4 * N];    // số lần bị cấm nhỏ nhất trong nút
int tot[4 * N];    // f[l-1] lớn nhất trong các l đạt số lần cấm nhỏ nhất
int cho[4 * N];    // phần cộng chưa đẩy xuống con

void gop(int nut) {
    int a = 2 * nut, b = 2 * nut + 1;

    cam[nut] = min(cam[a], cam[b]) + cho[nut];
    tot[nut] = -1;

    if (cam[a] <= cam[b]) tot[nut] = max(tot[nut], tot[a]);
    if (cam[b] <= cam[a]) tot[nut] = max(tot[nut], tot[b]);
}

// Cộng x vào số lần cấm của các l trong [u, v].
void cong(int nut, int l, int r, int u, int v, int x) {
    if (u > v || v < l || r < u) return;

    if (u <= l && r <= v) {
        cam[nut] += x;
        cho[nut] += x;
        return;
    }

    int giua = (l + r) / 2;

    cong(2 * nut, l, giua, u, v, x);
    cong(2 * nut + 1, giua + 1, r, u, v, x);

    gop(nut);
}

// Mở vị trí l = i với giá trị f[i-1].
void dat(int nut, int l, int r, int i, int giaTri) {
    if (l == r) {
        tot[nut] = giaTri;
        return;
    }

    int giua = (l + r) / 2;

    if (i <= giua) dat(2 * nut, l, giua, i, giaTri);
    else           dat(2 * nut + 1, giua + 1, r, i, giaTri);

    gop(nut);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    // Nén giá trị về 0, 1, 2, ... để dùng mảng thay cho map.
    vector<int> giaTri(a.begin() + 1, a.end());
    sort(giaTri.begin(), giaTri.end());
    giaTri.erase(unique(giaTri.begin(), giaTri.end()), giaTri.end());

    int m = giaTri.size();
    vector<int> dau(m, 0), cuoi(m, 0), ganNhat(m, 0);

    for (int i = 1; i <= n; i++) {
        a[i] = lower_bound(giaTri.begin(), giaTri.end(), a[i]) - giaTri.begin();

        if (dau[a[i]] == 0) dau[a[i]] = i;
        cuoi[a[i]] = i;
    }

    // Vị trí chưa mở có tot = -1 nên không ảnh hưởng tới kết quả.
    fill(tot, tot + 4 * N, -1);

    int f = 0;

    for (int r = 1; r <= n; r++) {
        dat(1, 1, n, r, f);

        int v = a[r];
        int batDau = dau[v];
        int truoc = ganNhat[v] > 0 ? ganNhat[v] : batDau;

        if (r == cuoi[v]) {
            // v không còn xuất hiện nữa: bỏ hết phần đã cấm.
            cong(1, 1, n, batDau + 1, truoc, -1);
        } else {
            // Phần cấm của v dài thêm tới r.
            cong(1, 1, n, truoc + 1, r, +1);
        }

        ganNhat[v] = r;

        f = tot[1] + 1;
    }

    cout << f << '\n';

    return 0;
}
