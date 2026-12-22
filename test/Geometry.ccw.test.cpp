// competitive-verifier: PROBLEM https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/1/CGL_1_C
#include "geometry.hpp"
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    using Point = Geometry::Vec2<long long>;
    Point A, B;
    cin >> A >> B;
    int q;
    cin >> q;
    while (q--) {
        Point C;
        cin >> C;
        int res = ccw(A, B, C);
        if (res == 1) cout << "COUNTER_CLOCKWISE" << '\n';
        if (res == -1) cout << "CLOCKWISE" << '\n';
        if (res == 2) cout << "ONLINE_BACK" << '\n';
        if (res == -2) cout << "ONLINE_FRONT" << '\n';
        if (res == 0) cout << "ON_SEGMENT" << '\n';
    }
}