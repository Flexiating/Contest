// SAI: lấy khoảng cách |dx| + |dy| + |dz|, quên rằng có lúc phải đi vòng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b, c, x, y, z, u, v, w;
    cin >> a >> b >> c >> x >> y >> z >> u >> v >> w;

    cout << abs(x - u) + abs(y - v) + abs(z - w) << endl;

    return 0;
}
