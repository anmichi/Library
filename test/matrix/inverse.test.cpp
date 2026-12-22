// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/inverse_matrix
#include "matrix.hpp"
#include "modint.hpp"
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n;
    cin >> n;
    Matrix<modint<998244353>> a(n);
    cin >> a;
    if (auto b = a.inverse())
        cout << *b << '\n';
    else
        cout << -1 << '\n';
}