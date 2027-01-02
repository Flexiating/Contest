// K dãy con nhỏ nhất - O((N + K) log N)
//
// Các dãy con giống nhau về nội dung đứng cạnh nhau trong thứ tự từ điển. Một trạng
// thái là danh sách (tăng dần, có lặp) các vị trí kết thúc của mọi dãy con có cùng
// một nội dung; trạng thái đó in ra mã băm đúng bằng số phần tử của danh sách.
//
// Sau đó thêm một phần tử: thử các giá trị v tăng dần có mặt sau vị trí kết thúc
// nhỏ nhất. Giá trị tiếp theo tìm bằng cây phân đoạn trên "vị trí cuối cùng của
// mỗi giá trị". Danh sách mới được tạo bằng hai con trỏ; nếu nó dài hơn số dòng
// còn phải in thì cắt bớt. Nhờ vậy tổng công việc tỉ lệ với số dòng in ra.
//
// Độ sâu có thể tới N nên dùng ngăn xếp thay cho đệ quy.

#include <bits/stdc++.h>
using namespace std;

const int MAX_GIA_TRI = 100'000;
const int SO_LA = 1 << 17;

int cuoiCung[2 * SO_LA];   // cây phân đoạn: vị trí cuối cùng lớn nhất trong nút

// Giá trị nhỏ nhất lớn hơn v có vị trí cuối cùng lớn hơn viTri, hoặc 0.
int giaTriTiep(int v, int viTri) {
    int nut = v + 1 + SO_LA;

    while (cuoiCung[nut] <= viTri) {
        while (nut & 1) nut /= 2;   // con phải: đi lên
        if (nut == 0) return 0;
        nut++;                      // sang anh em bên phải
    }

    while (nut < SO_LA) {
        nut *= 2;
        if (cuoiCung[nut] <= viTri) nut++;
    }

    return nut - SO_LA;
}

struct TrangThai {
    vector<int> ketThuc;
    long long bam;
    int giaTri;   // giá trị vừa thử để nối thêm
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    long long coSo, mod;
    cin >> n >> k >> coSo >> mod;

    vector<vector<int>> viTri(MAX_GIA_TRI + 1);

    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        viTri[a].push_back(i);
        cuoiCung[a + SO_LA] = i;
    }

    for (int i = SO_LA - 1; i >= 1; i--) cuoiCung[i] = max(cuoiCung[2 * i], cuoiCung[2 * i + 1]);

    vector<TrangThai> nganXep;
    nganXep.push_back({{0}, 0, 0});   // dãy rỗng, kết thúc ở vị trí 0

    while (k > 0 && !nganXep.empty()) {
        TrangThai &nay = nganXep.back();

        int v = giaTriTiep(nay.giaTri, nay.ketThuc[0]);

        if (v == 0) {
            nganXep.pop_back();
            continue;
        }

        nay.giaTri = v;

        // Mỗi vị trí p của v được nối sau mọi vị trí kết thúc nhỏ hơn p.
        const vector<int> &ds = viTri[v];
        vector<int> moi;
        size_t soTruoc = 0;

        for (size_t t = upper_bound(ds.begin(), ds.end(), nay.ketThuc[0]) - ds.begin(); t < ds.size(); t++) {
            while (soTruoc < nay.ketThuc.size() && nay.ketThuc[soTruoc] < ds[t]) soTruoc++;

            int them = min<long long>(soTruoc, k - (long long) moi.size());
            moi.insert(moi.end(), them, ds[t]);

            if ((int) moi.size() == k) break;
        }

        long long bam = (nay.bam * coSo + v) % mod;

        for (size_t i = 0; i < moi.size(); i++) cout << bam << '\n';
        k -= moi.size();

        nganXep.push_back({moi, bam, 0});
    }

    return 0;
}
