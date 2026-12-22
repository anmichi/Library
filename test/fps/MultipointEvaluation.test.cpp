// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/multipoint_evaluation
#include "fps/multipoint-evaluation.hpp"
using mint = atcoder::modint998244353;
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int n, m;
    cin >> n >> m;
    vector<mint> c(n);
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        c[i] = a;
    }
    vector<mint> p(m);
    for (int i = 0; i < m; i++) {
        int a;
        cin >> a;
        p[i] = a;
    }
    vector<mint> ans = MultiEval(c, p);
    for (auto& x : ans) cout << x.val() << " ";
    cout << '\n';
}