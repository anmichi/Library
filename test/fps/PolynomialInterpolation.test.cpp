// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/polynomial_interpolation
#include "fps/polynomial-interpolation.hpp"
using mint = atcoder::modint998244353;
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n;
    cin >> n;
    vector<mint> x(n), y(n);
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        x[i] = a;
    }
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        y[i] = a;
    }
    vector<mint> ans = Interpolation(x, y);
    for (auto& x : ans) cout << x.val() << " ";
    cout << '\n';
}