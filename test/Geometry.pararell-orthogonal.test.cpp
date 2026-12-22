// competitive-verifier: PROBLEM https://onlinejudge.u-aizu.ac.jp/courses/library/4/CGL/2/CGL_2_A
#include "geometry.hpp"
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int q;
    cin >> q;
    while (q--) {
        Geometry::intSegment L, M;
        cin >> L >> M;
        if (L.isParallelTo(M))
            cout << 2 << '\n';
        else if (L.isOrthogonalTo(M))
            cout << 1 << '\n';
        else
            cout << 0 << '\n';
    }
}