// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/matrix_det
#include "matrix.hpp"
#include "modint.hpp"
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n;
    cin >> n;
    Matrix<modint<998244353>> a(n);
    cin >> a;
    cout << a.determinant() << '\n';
}